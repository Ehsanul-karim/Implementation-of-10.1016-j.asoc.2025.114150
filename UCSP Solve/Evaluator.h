#pragma once
#include <vector>
#include "Instance.h"
#include "ObjectiveBreakdown.h"
#include "Schedule.h"
using namespace std;

// The objective F of a timetable (lower is better), computed exactly like the authors'
// obj_func_all() in obj_function.py and c_obj_fun() in GA_RG_HH.py.
//
// Each college (data file) is scored on its own blocks:
//   F1 evening       : sum of weeks x classes of the blocks in period 4
//   F2 balance       : how unevenly each class's lectures spread over the 5 days
//   F3 continuity    : teachers who like paired slots get pairs, others get single slots
//   F4 teacher day   : sum of like1[day] x weeks
//   F5 course period : sum of like[period] x weeks
//   F6 same course   : the same course twice in one day for a class
//   F7 rooms         : rooms used by ALL colleges together x 400
// Each term is normalised with the authors' bounds, then
//   F_college = 2 n1 + 2 n2 - n3 - n4 - n5 + 2 n6 + n7,  rounded to 4 decimals,
//   F         = mean of F_college over all colleges.
// Details and the reasons behind each bound: project doc day3-objective-spec.md.
const double TERM_WEIGHTS[NUM_TERMS] = { 2, 2, 1, 1, 1, 2, 1 };   // weight in obj_function.py

class Evaluator {
public:
    Evaluator(Instance& instance);

    // F of the whole timetable
    double evaluate(Schedule& schedule);

    // F of one college, rounded to 4 decimals like Python's round(value, 4).
    // raw and norm get the 7 term values (index 0 = F1 ... 6 = F7).
    // For F2, raw is p22 = p2 x class hours, as in obj_func_detail().
    double evaluateFile(Schedule& schedule, int file, vector<double>& raw, vector<double>& norm);

    // Every term of every college (raw and normalised) plus the college values
    ObjectiveBreakdown breakdown(Schedule& schedule);

private:
    double eveningLoad(Schedule& schedule, int file);       // F1
    double classBalance(Schedule& schedule, int file);      // F2 (p2, before x class hours)
    double teacherContinuity(Schedule& schedule, int file); // F3
    double teacherDays(Schedule& schedule, int file);       // F4
    double coursePeriods(Schedule& schedule, int file);     // F5
    double sameCourseInDay(Schedule& schedule, int file);   // F6
    double roomsUsed(Schedule& schedule);                   // F7

    static double normalize(double value, double minValue, double maxValue);
    static double round4(double value);

    Instance* instance;
    int numFiles;
    vector<vector<int>> fileTasks;      // [file] -> task indices
    vector<vector<int>> fileClasses;    // [file] -> class indices (every CL row)
    vector<vector<int>> fileTeachers;   // [file] -> teacher indices (every M_T row)
    vector<int> classPos;               // [class] -> position inside its file's class list
};
