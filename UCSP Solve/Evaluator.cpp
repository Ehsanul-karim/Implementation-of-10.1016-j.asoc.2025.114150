#include "Evaluator.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>

Evaluator::Evaluator(Instance& instance) {
    this->instance = &instance;
    numFiles = instance.getNumFiles();
    fileTasks.assign(numFiles, vector<int>());
    fileClasses.assign(numFiles, vector<int>());
    fileTeachers.assign(numFiles, vector<int>());

    for (CourseTask& task : instance.getTasks()) {
        fileTasks[task.getFile()].push_back(task.getIndex());
    }
    classPos.assign(instance.getClasses().size(), -1);
    for (StudentClass& sc : instance.getClasses()) {
        classPos[sc.getIndex()] = (int)fileClasses[sc.getFile()].size();
        fileClasses[sc.getFile()].push_back(sc.getIndex());
    }
    for (Teacher& t : instance.getTeachers()) {
        fileTeachers[t.getFile()].push_back(t.getIndex());
    }
}

double Evaluator::evaluate(Schedule& schedule) {
    vector<double> raw, norm;
    double total = 0;
    for (int f = 0; f < numFiles; f++) {
        total += evaluateFile(schedule, f, raw, norm);
    }
    return total / numFiles;   // c_obj_fun: the mean is not rounded again
}

ObjectiveBreakdown Evaluator::breakdown(Schedule& schedule) {
    ObjectiveBreakdown result;
    vector<double> raw, norm;
    for (int f = 0; f < numFiles; f++) {
        double value = evaluateFile(schedule, f, raw, norm);
        result.addCollege(instance->getFileNames()[f], raw, norm, value);
    }
    return result;
}

double Evaluator::evaluateFile(Schedule& schedule, int file, vector<double>& raw, vector<double>& norm) {
    // Bounds of obj_func_all. Integer divisions (//) are kept on purpose.
    int numTasks = (int)fileTasks[file].size();
    int numTeachers = (int)fileTeachers[file].size();
    int K = numTasks * 2 * TOTAL_WEEKS;   // "classroom_obj"

    double classHours = 0;   // sum of block weeks (not x classes)
    for (int t : fileTasks[file]) {
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {
            if (schedule.isPlaced(b)) {
                classHours += schedule.getBlockWeeks(b);
            }
        }
    }

    raw.assign(NUM_TERMS, 0);
    norm.assign(NUM_TERMS, 0);
    raw[0] = eveningLoad(schedule, file);
    raw[1] = classBalance(schedule, file) * classHours;
    raw[2] = teacherContinuity(schedule, file);
    raw[3] = teacherDays(schedule, file);
    raw[4] = coursePeriods(schedule, file);
    raw[5] = sameCourseInDay(schedule, file);
    raw[6] = roomsUsed(schedule);

    norm[0] = normalize(raw[0], 0, 2 * K / SLOTS_PER_DAY);
    norm[1] = normalize(raw[1], 0, classHours);
    norm[2] = normalize(raw[2], -numTeachers * 10, numTeachers * 10);
    norm[3] = normalize(raw[3], -K, K);
    norm[4] = normalize(raw[4], -K, K);
    norm[5] = normalize(raw[5], 0, numTasks / 2 * TOTAL_WEEKS);
    norm[6] = normalize(raw[6], K / 2, K * 2) / numFiles;

    // Same order of + and - as obj_func_all, so the floating point sum is the same
    double value = TERM_WEIGHTS[0] * norm[0] + TERM_WEIGHTS[1] * norm[1] - TERM_WEIGHTS[2] * norm[2]
                 - TERM_WEIGHTS[3] * norm[3] - TERM_WEIGHTS[4] * norm[4] + TERM_WEIGHTS[5] * norm[5]
                 + TERM_WEIGHTS[6] * norm[6];
    return round4(value);
}

// F1: blocks in the evening (period 4), weighted by weeks x number of classes
double Evaluator::eveningLoad(Schedule& schedule, int file) {
    double p1 = 0;
    for (int t : fileTasks[file]) {
        CourseTask& task = instance->getTasks()[t];
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {
            if (schedule.isPlaced(b) && isEvening(schedule.getSlot(b))) {
                p1 += schedule.getBlockWeeks(b) * task.getNumClasses();
            }
        }
    }
    return p1;
}

// F2 (p2): for every class of the file, count its lectures per (week, day). A block of
// w weeks counts in weeks 0..w-1. Take the population std over the 5 days of each week,
// average over all 16 weeks, then average over every class of the file (unused ones too).
double Evaluator::classBalance(Schedule& schedule, int file) {
    int numClasses = (int)fileClasses[file].size();
    if (numClasses == 0) {
        return 0;
    }
    vector<int> dist(numClasses * TOTAL_WEEKS * DAYS_PER_WEEK, 0);   // [class][week][day]
    for (int t : fileTasks[file]) {
        CourseTask& task = instance->getTasks()[t];
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {
            if (!schedule.isPlaced(b)) {
                continue;
            }
            int day = dayOf(schedule.getSlot(b));
            int weeks = min(schedule.getBlockWeeks(b), TOTAL_WEEKS);
            for (int c : task.getClasses()) {
                int base = classPos[c] * TOTAL_WEEKS * DAYS_PER_WEEK;
                for (int w = 0; w < weeks; w++) {
                    dist[base + w * DAYS_PER_WEEK + day]++;
                }
            }
        }
    }

    double sumOverClasses = 0;
    for (int k = 0; k < numClasses; k++) {
        double sumOverWeeks = 0;
        for (int w = 0; w < TOTAL_WEEKS; w++) {
            int* row = &dist[(k * TOTAL_WEEKS + w) * DAYS_PER_WEEK];
            double mean = 0;
            for (int d = 0; d < DAYS_PER_WEEK; d++) {
                mean += row[d];
            }
            mean /= DAYS_PER_WEEK;
            double var = 0;
            for (int d = 0; d < DAYS_PER_WEEK; d++) {
                var += (row[d] - mean) * (row[d] - mean);
            }
            sumOverWeeks += sqrt(var / DAYS_PER_WEEK);   // ddof = 0, like numpy.std
        }
        sumOverClasses += sumOverWeeks / TOTAL_WEEKS;
    }
    return sumOverClasses / numClasses;
}

// F3: the pairs are periods (0,1) and (2,3) of each day; the evening never pairs.
//   like3 =  1 : +1 for every pair the teacher fills completely
//   like3 = -1 : +(slots - 2 x pairs) / 2, rounded down (the authors' formula)
// The total is x 10.
double Evaluator::teacherContinuity(Schedule& schedule, int file) {
    int p3 = 0;
    for (int t : fileTeachers[file]) {
        Teacher& teacher = instance->getTeachers()[t];
        int slots = 0;
        int pairs = 0;
        for (int s = 0; s < SLOTS_PER_WEEK; s++) {
            if (schedule.isTeacherBusy(t, s)) {
                slots++;
            }
        }
        for (int d = 0; d < DAYS_PER_WEEK; d++) {
            for (int p = 0; p <= 2; p += 2) {
                int s = d * SLOTS_PER_DAY + p;
                if (schedule.isTeacherBusy(t, s) && schedule.isTeacherBusy(t, s + 1)) {
                    pairs++;
                }
            }
        }
        if (teacher.getContinuity() == 1) {
            p3 += pairs;
        }
        else if (teacher.getContinuity() == -1) {
            p3 += (slots - pairs * 2) / 2;   // never negative, so / is Python's //
        }
    }
    return p3 * 10;
}

// F4: teacher's day preference x weeks
double Evaluator::teacherDays(Schedule& schedule, int file) {
    double p4 = 0;
    for (int t : fileTasks[file]) {
        CourseTask& task = instance->getTasks()[t];
        Teacher& teacher = instance->getTeachers()[task.getTeacher()];
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {
            if (schedule.isPlaced(b)) {
                p4 += teacher.getSlotPreference(schedule.getSlot(b)) * schedule.getBlockWeeks(b);
            }
        }
    }
    return p4;
}

// F5: course's period suitability x weeks
double Evaluator::coursePeriods(Schedule& schedule, int file) {
    double p5 = 0;
    for (int t : fileTasks[file]) {
        CourseTask& task = instance->getTasks()[t];
        Course& course = instance->getCourses()[task.getCourse()];
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {
            if (schedule.isPlaced(b)) {
                p5 += course.getSlotPreference(schedule.getSlot(b)) * schedule.getBlockWeeks(b);
            }
        }
    }
    return p5;
}

// F6: copies course_perday() literally, including its visiting order (room by room,
// slot by slot) and its quirk: once one class of a block has seen the course that day,
// the later classes of that block do not record it.
double Evaluator::sameCourseInDay(Schedule& schedule, int file) {
    int numClasses = (int)fileClasses[file].size();
    // seen[class position][day] = (course, weeks) pairs, used as a set
    vector<vector<vector<pair<int, int>>>> seen(numClasses, vector<vector<pair<int, int>>>(DAYS_PER_WEEK));
    double p6 = 0;
    int numRooms = (int)instance->getClassrooms().size();
    for (int room = 0; room < numRooms; room++) {
        for (int slot = 0; slot < SLOTS_PER_WEEK; slot++) {
            int b = schedule.getBlockAt(room, slot);
            if (b == -1) {
                continue;
            }
            CourseTask& task = instance->getTasks()[schedule.getBlockTask(b)];
            if (task.getFile() != file) {
                continue;
            }
            int day = dayOf(slot);
            int course = task.getCourse();
            int weeks = schedule.getBlockWeeks(b);
            bool sign = false;
            for (int c : task.getClasses()) {
                vector<pair<int, int>>& set = seen[classPos[c]][day];
                for (pair<int, int>& x : set) {
                    if (x.first == course) {
                        sign = true;
                        p6 += min(weeks, x.second);
                    }
                }
                if (!sign) {
                    set.push_back(make_pair(course, weeks));   // not matched, so not in the set yet
                }
            }
        }
    }
    return p6;
}

// F7: rooms used by any college x (16 weeks x 25 slots)
double Evaluator::roomsUsed(Schedule& schedule) {
    return (double)schedule.getNumRoomsUsed() * TOTAL_WEEKS * SLOTS_PER_WEEK;
}

double Evaluator::normalize(double value, double minValue, double maxValue) {
    if (maxValue == minValue) {
        return 0.5;   // as in obj_function.py
    }
    return (value - minValue) / (maxValue - minValue);
}

// Python's round(x, 4): correctly rounded from the exact binary value, as printf does
double Evaluator::round4(double value) {
    char text[64];
    snprintf(text, sizeof(text), "%.4f", value);
    return strtod(text, nullptr);
}
