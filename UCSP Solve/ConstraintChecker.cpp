#include "ConstraintChecker.h"

// slot 7 -> "Tue p2"
static string slotName(int slot) {
    return dayNames[dayOf(slot)] + "-p" + to_string(periodOf(slot));
}

ConstraintChecker::ConstraintChecker(Instance& instance) {
    this->instance = &instance;

    // Rule 4 never changes, so list the allowed rooms of every task once
    vector<CourseTask>& tasks = instance.getTasks();
    for (int t = 0; t < (int)tasks.size(); t++) {
        vector<int> rooms;
        for (int type = 0; type < ROOM_TYPE_COUNT; type++) {
            if (tasks[t].allowsRoom(RoomType(type))) {
                for (int room : instance.getRoomsOfType(RoomType(type))) {
                    rooms.push_back(room);
                }
            }
        }
        allowedRooms.push_back(rooms);
    }
}

bool ConstraintChecker::isSlotFree(Schedule& schedule, int task, int slot) {
    CourseTask& ct = instance->getTasks()[task];

    // rule 3: teacher
    if (schedule.isTeacherBusy(ct.getTeacher(), slot)) {
        return false;
    }
    // rule 2: every class of the task
    for (int c : ct.getClasses()) {
        if (schedule.isClassBusy(c, slot)) {
            return false;
        }
    }
    return true;
}

bool ConstraintChecker::canPlace(Schedule& schedule, int block, int room, int slot) {
    int task = schedule.getBlockTask(block);
    CourseTask& ct = instance->getTasks()[task];

    // rule 1: room empty
    if (!schedule.isRoomFree(room, slot)) {
        return false;
    }
    // rule 4: room type
    if (!ct.allowsRoom(instance->getClassrooms()[room].getType())) {
        return false;
    }
    // rules 2 and 3
    return isSlotFree(schedule, task, slot);
}

vector<string> ConstraintChecker::validate(Schedule& schedule) {
    vector<string> problems;
    vector<Classroom>& rooms = instance->getClassrooms();
    vector<StudentClass>& classes = instance->getClasses();
    vector<Teacher>& teachers = instance->getTeachers();

    // Count from scratch how many blocks use each room / class / teacher in each slot
    vector<vector<int>> roomCount(rooms.size(), vector<int>(SLOTS_PER_WEEK, 0));
    vector<vector<int>> classCount(classes.size(), vector<int>(SLOTS_PER_WEEK, 0));
    vector<vector<int>> teacherCount(teachers.size(), vector<int>(SLOTS_PER_WEEK, 0));

    for (int b = 0; b < schedule.getNumBlocks(); b++) {
        if (!schedule.isPlaced(b)) {
            continue;
        }
        int room = schedule.getRoom(b);
        int slot = schedule.getSlot(b);
        CourseTask& task = instance->getTasks()[schedule.getBlockTask(b)];

        roomCount[room][slot]++;
        for (int c : task.getClasses()) {
            classCount[c][slot]++;
        }
        teacherCount[task.getTeacher()][slot]++;

        // rule 4
        RoomType type = rooms[room].getType();
        if (!task.allowsRoom(type)) {
            problems.push_back("room type: block " + to_string(b) + " (task id " + to_string(task.getId()) +
                               ") is in " + rooms[room].getName() + " of type " + room_type_names[type]);
        }
    }

    for (int slot = 0; slot < SLOTS_PER_WEEK; slot++) {
        // rule 1
        for (int r = 0; r < (int)rooms.size(); r++) {
            if (roomCount[r][slot] > 1) {
                problems.push_back("room clash: " + rooms[r].getName() + " has " +
                                   to_string(roomCount[r][slot]) + " blocks on " + slotName(slot));
            }
        }
        // rule 2
        for (int c = 0; c < (int)classes.size(); c++) {
            if (classCount[c][slot] > 1) {
                problems.push_back("class clash: class " + classes[c].getName() + " has " +
                                   to_string(classCount[c][slot]) + " lectures on " + slotName(slot));
            }
        }
        // rule 3
        for (int t = 0; t < (int)teachers.size(); t++) {
            if (teacherCount[t][slot] > 1) {
                problems.push_back("teacher clash: teacher " + teachers[t].getName() + " has " +
                                   to_string(teacherCount[t][slot]) + " lectures on " + slotName(slot));
            }
        }
    }
    return problems;
}
