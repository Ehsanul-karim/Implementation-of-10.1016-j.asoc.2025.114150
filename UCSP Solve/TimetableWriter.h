#pragma once
#include <string>
#include "Instance.h"
#include "ObjectiveBreakdown.h"
#include "Schedule.h"
using namespace std;

// Writes timetables and their scores to CSV, so tools/check_objective.py can score the
// same timetable with the authors' Python code and compare.
//
// Timetable CSV, one row per placed block:
//   file, file_name, task_id, block, weeks, room, room_name, slot
//   file      = college number inside the instance (0, 1, ...), file_name = "data2" etc.
//   task_id   = id column of CT_test, block = which block of that task (0, 1, ...)
//   room      = room index = row of classrooms.csv (same order as the authors' classrooms.xlsx)
//   slot      = 0..24 (day = slot / 5, period = slot % 5)
//
// Objective CSV, one row per college plus one "all" row per timetable:
//   timetable, college, file_name, value, n1..n7, r1..r7
//   "all" row: value = F of the timetable, n/r = the authors' averaged detail
class TimetableWriter {
public:
    static void writeTimetable(const string& path, Instance& instance, Schedule& schedule);

    // Starts a new objective CSV (writes the header), or adds one timetable's rows to it
    static void startObjectiveFile(const string& path);
    static void appendObjective(const string& path, const string& timetableName, ObjectiveBreakdown& breakdown);
};
