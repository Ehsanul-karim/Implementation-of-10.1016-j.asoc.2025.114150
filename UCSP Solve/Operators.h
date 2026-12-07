#pragma once
#include <climits>
#include <random>
#include <string>
#include <vector>
#include "ConstraintChecker.h"
#include "Instance.h"
#include "Schedule.h"
using namespace std;

const int NUM_OPERATORS = 10;
const string OPERATOR_NAMES[NUM_OPERATORS] = { "L1 slot swap", "L2 (=L5)", "L3 room-type swap", "L4 random move",
                                               "L5 evening", "L6 same course/day", "L7 course period",
                                               "L8 teacher day", "L9 continuity", "L10 nothing" };

// The ten low-level operators, written after update_sva() and the A_/B_ functions in GA_RG_HH.py.
// apply(op) runs operator op once for every college (file), one after another, like update_sva().
//
//   0  L1  A_swap_random_timeslots        : swap two slots (evening<->evening, day<->day) in every room of the college
//   1  L2  the authors' code runs B_night here (A_reverse_consecutive_timeslots is commented out), so we do too
//   2  L3  A_swap_classroom_type_timeslots: like L1, but in every room of one random room type
//   3  L4  A_random                       : move one random block to another cell
//   4  L5  B_night      (F1): move the heaviest evening block (weeks x classes) to a day slot
//   5  L6  B_course     (F6): move a block whose course one of its classes already has that day
//   6  L7  B_c_course   (F5): move a block to a period its course likes better
//   7  L8  B_c_teacher  (F4): move a block to a day its teacher likes better
//   8  L9  B_method     (F3): move a block of a "likes pairs" teacher next to another of its blocks
//   9  L10 do nothing
//
// Every move is checked BEFORE it is made (pre-check), never repaired afterwards.
// Block b1 may trade places with the cell (room, slot) only if
//   - the cell is empty, or holds a block of the SAME college with a DIFFERENT course whose task
//     allows b1's old room type (the authors' condition), and
//   - canSwap() finds no teacher or class clash (the authors' check()).
// The candidate rooms always have one of b1's allowed types, so rule 4 holds both ways.
class Operators {
public:
    Operators(Instance& instance, ConstraintChecker& checker);

    void apply(int op, Schedule& schedule, mt19937& rng);

    // The authors' check(): may block b1 and the content of (room, slot) trade places without a
    // teacher or class clash? Like check(), a move to the same slot is always refused, and so is a
    // swap of two blocks that share a teacher or a class.
    bool canSwap(Schedule& schedule, int b1, int room, int slot);

private:
    // One call of each operator for one college. rooms = rooms that hold a block of this college.
    void swapSlots(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);       // L1, L3
    void randomMove(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);      // L4
    void evening(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);         // L5
    void sameCourseDay(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);   // L6
    void coursePeriod(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);    // L7
    void teacherDay(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);      // L8
    void continuity(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng);      // L9

    // Try the slots in random order, and for each slot the rooms in random order.
    // The first cell that passes targetOk() and canSwap() wins. Returns false if none did.
    bool tryMove(Schedule& schedule, int b1, vector<int> slots, vector<int> rooms, mt19937& rng,
                 int maxWeight = INT_MAX);
    // maxWeight: the block already in the cell must weigh less than this (used by L5)
    bool targetOk(Schedule& schedule, int b1, int room, int slot, int maxWeight);
    void swapCells(Schedule& schedule, int b1, int room, int slot);

    vector<int> usedRooms(Schedule& schedule, int file);                // rooms holding a block of this college
    vector<int> blocksOf(Schedule& schedule, int file);                 // placed blocks of this college
    vector<int> suitableRooms(Schedule& schedule, vector<int>& rooms, int block);   // rooms of an allowed type
    CourseTask& taskOf(Schedule& schedule, int block) {
        return instance->getTasks()[schedule.getBlockTask(block)];
    }
    int weight(Schedule& schedule, int block) {   // weeks x classes, as in B_night
        return schedule.getBlockWeeks(block) * taskOf(schedule, block).getNumClasses();
    }

    Instance* instance;
    ConstraintChecker* checker;
};
