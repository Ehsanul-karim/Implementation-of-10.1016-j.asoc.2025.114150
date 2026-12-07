#pragma once
#include <random>
#include <vector>
#include "ConstraintChecker.h"
#include "Instance.h"
#include "Schedule.h"
using namespace std;

// Builds one random, valid starting timetable, the same way as the authors'
// schedule_courses() in GA_RG_HH.py:
//
//   - Files (colleges) are placed one after another. Rooms taken by earlier files stay
//     taken; that shared room grid is the only link between files.
//   - Inside a file, tasks with MORE classes go first. Ties keep their file order
//     (stable sort, like Python's sorted()).
//   - For each block: list every (slot, room) pair where canPlace() says yes.
//     With probability 0.98, choose at random among the pairs whose room is already
//     in use (holds at least one block, from any file). Otherwise, or if no used room
//     fits, choose at random among all pairs. Reusing rooms keeps the number of rooms low.
//   - If a block has no pair at all, the file is stuck: remove that file's blocks and
//     start the file again. Earlier files are kept.
class GreedyInitializer {
public:
    GreedyInitializer(Instance& instance, ConstraintChecker& checker);

    // Fills the schedule (it is cleared first). Returns the number of restarts it needed.
    // The authors retry forever; here we stop after maxRestarts per file and throw an error.
    int build(Schedule& schedule, mt19937& rng, int maxRestarts = 1000);

    // Tasks of one file, in the order they get placed
    vector<int>& getTaskOrder(int file) {
        return taskOrder[file];
    }

private:
    bool placeFile(Schedule& schedule, int file, mt19937& rng);   // one try; false = stuck
    void removeFile(Schedule& schedule, int file);

    Instance* instance;
    ConstraintChecker* checker;
    double reuseProbability;
    vector<vector<int>> taskOrder;   // [file] -> task indices, sorted, made once
};
