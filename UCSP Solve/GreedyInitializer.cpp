#include "GreedyInitializer.h"
#include <algorithm>
#include <stdexcept>

GreedyInitializer::GreedyInitializer(Instance& instance, ConstraintChecker& checker) {
    this->instance = &instance;
    this->checker = &checker;
    this->reuseProbability = 0.98;

    // Split the tasks by file, then sort each file: more classes first.
    // stable_sort keeps tasks with the same number of classes in their file order.
    vector<CourseTask>& tasks = instance.getTasks();
    taskOrder.assign(instance.getNumFiles(), vector<int>());
    for (int t = 0; t < (int)tasks.size(); t++) {
        taskOrder[tasks[t].getFile()].push_back(t);
    }
    for (int f = 0; f < instance.getNumFiles(); f++) {
        stable_sort(taskOrder[f].begin(), taskOrder[f].end(), [&tasks](int a, int b) {
            return tasks[a].getNumClasses() > tasks[b].getNumClasses();
        });
    }
}

int GreedyInitializer::build(Schedule& schedule, mt19937& rng, int maxRestarts) {
    schedule.clear();
    int restarts = 0;
    for (int f = 0; f < instance->getNumFiles(); f++) {
        int restartsOfThisFile = 0;
        while (!placeFile(schedule, f, rng)) {
            removeFile(schedule, f);   // stuck: throw away this file's blocks and try again
            restarts++;
            restartsOfThisFile++;
            if (restartsOfThisFile > maxRestarts) {
                throw runtime_error("GreedyInitializer: file " + instance->getFileNames()[f] +
                                    " still stuck after " + to_string(maxRestarts) + " restarts");
            }
        }
    }
    return restarts;
}

bool GreedyInitializer::placeFile(Schedule& schedule, int file, mt19937& rng) {
    uniform_real_distribution<double> coin(0.0, 1.0);

    for (int t : taskOrder[file]) {
        int first = schedule.getFirstBlock(t);
        for (int b = first; b < first + schedule.getNumBlocksOf(t); b++) {

            // Every (slot, room) pair where this block may go
            vector<pair<int, int>> allPairs;    // (slot, room)
            vector<pair<int, int>> usedPairs;   // only the pairs whose room is already in use
            for (int slot = 0; slot < SLOTS_PER_WEEK; slot++) {
                if (!checker->isSlotFree(schedule, t, slot)) {
                    continue;   // teacher or a class is busy: no room will help
                }
                for (int room : checker->getAllowedRooms(t)) {
                    if (schedule.isRoomFree(room, slot)) {
                        allPairs.push_back(make_pair(slot, room));
                        if (schedule.getRoomUseCount(room) > 0) {
                            usedPairs.push_back(make_pair(slot, room));
                        }
                    }
                }
            }

            if (allPairs.empty()) {
                return false;   // stuck
            }

            pair<int, int> chosen;
            if (coin(rng) < reuseProbability && !usedPairs.empty()) {
                chosen = usedPairs[rng() % usedPairs.size()];
            }
            else {
                chosen = allPairs[rng() % allPairs.size()];
            }
            schedule.place(b, chosen.second, chosen.first);
        }
    }
    return true;
}

void GreedyInitializer::removeFile(Schedule& schedule, int file) {
    for (int b = 0; b < schedule.getNumBlocks(); b++) {
        int task = schedule.getBlockTask(b);
        if (schedule.isPlaced(b) && instance->getTasks()[task].getFile() == file) {
            schedule.remove(b);
        }
    }
}
