#include "TimetableWriter.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>

static ofstream openFile(const string& path, bool append) {
    ofstream out(path, append ? ios::app : ios::trunc);
    if (!out) {
        throw runtime_error("Cannot write " + path);
    }
    out << setprecision(17);   // full double precision, so Python sees the exact values
    return out;
}

void TimetableWriter::writeTimetable(const string& path, Instance& instance, Schedule& schedule) {
    ofstream out = openFile(path, false);
    out << "file,file_name,task_id,block,weeks,room,room_name,slot\n";
    for (int b = 0; b < schedule.getNumBlocks(); b++) {
        if (!schedule.isPlaced(b)) {
            continue;
        }
        int t = schedule.getBlockTask(b);
        CourseTask& task = instance.getTasks()[t];
        int room = schedule.getRoom(b);
        out << task.getFile() << "," << instance.getFileNames()[task.getFile()] << ","
            << task.getId() << "," << b - schedule.getFirstBlock(t) << "," << schedule.getBlockWeeks(b) << ","
            << room << "," << instance.getClassrooms()[room].getName() << "," << schedule.getSlot(b) << "\n";
    }
}

void TimetableWriter::startObjectiveFile(const string& path) {
    ofstream out = openFile(path, false);
    out << "timetable,college,file_name,value";
    for (int k = 1; k <= NUM_TERMS; k++) {
        out << ",n" << k;
    }
    for (int k = 1; k <= NUM_TERMS; k++) {
        out << ",r" << k;
    }
    out << "\n";
}

void TimetableWriter::appendObjective(const string& path, const string& timetableName, ObjectiveBreakdown& breakdown) {
    ofstream out = openFile(path, true);
    for (int c = 0; c < breakdown.getNumColleges(); c++) {
        out << timetableName << "," << c << "," << breakdown.getFileName(c) << "," << breakdown.getCollegeValue(c);
        for (int k = 0; k < NUM_TERMS; k++) {
            out << "," << breakdown.getNorm(c, k);
        }
        for (int k = 0; k < NUM_TERMS; k++) {
            out << "," << breakdown.getRaw(c, k);
        }
        out << "\n";
    }
    vector<double> detail = breakdown.getAuthorsDetail();
    out << timetableName << ",all,," << breakdown.getValue();
    for (double d : detail) {
        out << "," << d;
    }
    out << "\n";
}
