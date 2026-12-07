#pragma once
#include <string>
#include <vector>
#include "Instance.h"
#include "Schedule.h"
using namespace std;


const string dayNames[DAYS_PER_WEEK] = { "Mon", "Tue", "Wed", "Thu", "Fri" };

// The hard rules. A block may go into (room, slot) only if
//   1. the room is empty in that slot
//   2. none of the task's classes has another lecture in that slot
//   3. the task's teacher has no other lecture in that slot
//   4. the room's type is one of the task's allowed types (cr_type)
// Soft rules (teacher days like1, continuity like3, course periods like) are NOT here.
// They only change the score, so they go into the objective function later.
class ConstraintChecker {
public:
    ConstraintChecker(Instance& instance);

    // Fast check, used before every move.
    // The block must NOT be placed when you ask (remove() it first), otherwise it
    // would clash with itself.
    bool canPlace(Schedule& schedule, int block, int room, int slot);

    // Rules 2 and 3 only: are the task's teacher and all its classes free in this slot?
    // Handy for finding a slot first and a room second.
    bool isSlotFree(Schedule& schedule, int task, int slot);

    // Rule 4, worked out once: the rooms whose type the task allows.
    vector<int>& getAllowedRooms(int task) {
        return allowedRooms[task];
    }

    // Slow full check, for tests only. It ignores Schedule's busy tables and recounts
    // everything from where each placed block is. Returns one line per broken rule,
    // so an empty list means the timetable is valid.
    // It does not complain about blocks that are not placed yet; check
    // schedule.getNumPlaced() == schedule.getNumBlocks() for that.
    vector<string> validate(Schedule& schedule);

private:
    Instance* instance;
    vector<vector<int>> allowedRooms;   // [task] -> room indices of an allowed type
};
