//#include <iostream>
//#include <iomanip>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#include "ConstraintChecker.h"
//#define DISPLAY_Instance(item) for(int q=0; q<instance.get##item().size(); q++)  instance.get##item()[q].print();
//
//using namespace std;
//
//// TEST HELPER ONLY. Puts a block into a random slot where its teacher and classes
//// are free, in the first allowed room that is empty. GreedyInitializer (Task 3) will
//// replace this with the paper's method.
//bool placeAnywhere(Schedule& schedule, ConstraintChecker& checker, int block, mt19937& rng) {
//    int task = schedule.getBlockTask(block);
//    int startSlot = rng() % SLOTS_PER_WEEK;
//
//    for (int i = 0; i < SLOTS_PER_WEEK; i++) {
//        int slot = (startSlot + i) % SLOTS_PER_WEEK;
//        if (!checker.isSlotFree(schedule, task, slot)) {
//            continue;
//        }
//        for (int room : checker.getAllowedRooms(task)) {
//            if (checker.canPlace(schedule, block, room, slot)) {
//                schedule.place(block, room, slot);
//                return true;
//            }
//        }
//    }
//    return false;
//}
//
//// Does any problem line from validate() start with this word?
//bool hasProblem(vector<string>& problems, string word) {
//    for (string& p : problems) {
//        if (p.rfind(word, 0) == 0) {
//            return true;
//        }
//    }
//    return false;
//}
//
//// Break each rule on purpose with place() (which does not check anything), and see that
////   canPlace() would have refused the move, and
////   validate() finds the broken rule afterwards.
//// Expects a full, valid schedule. Leaves it full and valid again.
//bool runRuleTests(Instance& instance, Schedule& schedule, ConstraintChecker& checker, mt19937& rng) {
//    // Pick a task with 2 placed blocks: b1 stays, b2 is used for the bad moves
//    int b1 = -1;
//    int b2 = -1;
//    for (int t = 0; t < (int)instance.getTasks().size() && b1 == -1; t++) {
//        int first = schedule.getFirstBlock(t);
//        if (schedule.getNumBlocksOf(t) >= 2 && schedule.isPlaced(first) && schedule.isPlaced(first + 1)) {
//            b1 = first;
//            b2 = first + 1;
//        }
//    }
//    if (b1 == -1) {
//        cout << "  no task with 2 placed blocks, tests skipped\n";
//        return true;
//    }
//    int task = schedule.getBlockTask(b2);
//    CourseTask& ct = instance.getTasks()[task];
//    schedule.remove(b2);
//    bool allOk = true;
//
//    // Test 1: same slot as b1 (same teacher, same classes), in an empty allowed room
//    int slot = schedule.getSlot(b1);
//    int freeRoom = -1;
//    for (int room : checker.getAllowedRooms(task)) {
//        if (schedule.isRoomFree(room, slot)) {
//            freeRoom = room;
//            break;
//        }
//    }
//    if (freeRoom != -1) {
//        bool refused = !checker.canPlace(schedule, b2, freeRoom, slot);
//        schedule.place(b2, freeRoom, slot);
//        vector<string> problems = checker.validate(schedule);
//        bool found = hasProblem(problems, "class clash") && hasProblem(problems, "teacher clash");
//        schedule.remove(b2);
//        // b1 and b2 shared the slot, so remove(b2) also cleared b1's teacher and class
//        // flags (busy is just true/false). Place b1 again to set them back.
//        // This is why place() must only ever be called after canPlace() said yes.
//        int room1 = schedule.getRoom(b1);
//        schedule.remove(b1);
//        schedule.place(b1, room1, slot);
//        cout << "  class + teacher clash : canPlace refused " << (refused ? "yes" : "NO")
//            << ", validate found it " << (found ? "yes" : "NO") << "\n";
//        allOk = allOk && refused && found;
//    }
//
//    // Test 2: a slot where teacher and classes are free, but the allowed room is taken
//    bool done = false;
//    for (int s = 0; s < SLOTS_PER_WEEK && !done; s++) {
//        if (!checker.isSlotFree(schedule, task, s)) {
//            continue;
//        }
//        for (int room : checker.getAllowedRooms(task)) {
//            if (!schedule.isRoomFree(room, s)) {
//                bool refused = !checker.canPlace(schedule, b2, room, s);
//                int other = schedule.getBlockAt(room, s);
//                schedule.remove(other);          // the grid holds one block per cell, so to
//                schedule.place(b2, room, s);     // put two blocks in one room we move "other"
//                schedule.place(other, room, s);  // back in on top: now 2 blocks claim the room
//                vector<string> problems = checker.validate(schedule);
//                bool found = hasProblem(problems, "room clash");
//                schedule.remove(other);
//                schedule.remove(b2);
//                schedule.place(other, room, s);
//                cout << "  room clash            : canPlace refused " << (refused ? "yes" : "NO")
//                    << ", validate found it " << (found ? "yes" : "NO") << "\n";
//                allOk = allOk && refused && found;
//                done = true;
//                break;
//            }
//        }
//    }
//
//    // Test 3: a free slot and an empty room of a type the task does not allow
//    done = false;
//    for (int s = 0; s < SLOTS_PER_WEEK && !done; s++) {
//        if (!checker.isSlotFree(schedule, task, s)) {
//            continue;
//        }
//        for (Classroom& room : instance.getClassrooms()) {
//            if (!ct.allowsRoom(room.getType()) && schedule.isRoomFree(room.getIndex(), s)) {
//                bool refused = !checker.canPlace(schedule, b2, room.getIndex(), s);
//                schedule.place(b2, room.getIndex(), s);
//                vector<string> problems = checker.validate(schedule);
//                bool found = hasProblem(problems, "room type");
//                schedule.remove(b2);
//                cout << "  wrong room type       : canPlace refused " << (refused ? "yes" : "NO")
//                    << ", validate found it " << (found ? "yes" : "NO") << "\n";
//                allOk = allOk && refused && found;
//                done = true;
//                break;
//            }
//        }
//    }
//
//    // Put b2 back properly; the schedule must be valid again
//    placeAnywhere(schedule, checker, b2, rng);
//    allOk = allOk && checker.validate(schedule).empty() && schedule.isConsistent();
//    return allOk;
//}
//
//// Day 2 Task 2 check: does ConstraintChecker keep every timetable valid?
////   step 1: place every block using canPlace()      -> validate() finds 0 problems?
////   step 2: 2000 random moves using canPlace()      -> still 0 problems?
////   Instance 1 also gets the rule tests above (rules broken on purpose).
//int main(int argc, char* argv[]) {
//    string dataRoot = "../data";
//    if (argc > 1) {
//        dataRoot = argv[1];
//    }
//
//    InstanceLoader loader(dataRoot);
//    mt19937 rng(1);   // fixed seed, so every run prints the same numbers
//    int numFailedInstances = 0;
//    try {
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            Schedule schedule(instance);
//            ConstraintChecker checker(instance);
//
//            // Step 1: place every block
//            int notPlaced = 0;
//            for (int b = 0; b < schedule.getNumBlocks(); b++) {
//                if (!placeAnywhere(schedule, checker, b, rng)) {
//                    notPlaced++;
//                }
//            }
//            vector<string> problems = checker.validate(schedule);
//            bool step1 = problems.empty() && schedule.isConsistent();
//
//            if (id == 1) {
//                cout << "Rule tests on " << instance.getName() << " (rules broken on purpose):\n";
//                bool testsOk = runRuleTests(instance, schedule, checker, rng);
//                cout << "  " << (testsOk ? "all rule tests OK" : "RULE TESTS FAILED") << "\n\n";
//                step1 = step1 && testsOk;
//            }
//
//            // Step 2: move random blocks. If a block finds no new place, put it back.
//            int moved = 0;
//            for (int i = 0; i < 2000; i++) {
//                int b = rng() % schedule.getNumBlocks();
//                if (!schedule.isPlaced(b)) {
//                    continue;
//                }
//                int oldRoom = schedule.getRoom(b);
//                int oldSlot = schedule.getSlot(b);
//                schedule.remove(b);
//                if (placeAnywhere(schedule, checker, b, rng)) {
//                    moved++;
//                }
//                else {
//                    schedule.place(b, oldRoom, oldSlot);
//                }
//            }
//            vector<string> problemsAfterMoves = checker.validate(schedule);
//            bool step2 = problemsAfterMoves.empty() && schedule.isConsistent();
//
//            bool ok = step1 && step2;
//            if (!ok) {
//                numFailedInstances++;
//                for (int p = 0; p < (int)problemsAfterMoves.size() && p < 5; p++) {
//                    cout << "    " << problemsAfterMoves[p] << "\n";
//                }
//            }
//            cout << left << setw(12) << instance.getName()
//                << " blocks " << setw(5) << schedule.getNumBlocks()
//                << " placed " << setw(5) << schedule.getNumPlaced()
//                << " not placed " << setw(3) << notPlaced
//                << " problems " << setw(3) << problems.size() + problemsAfterMoves.size()
//                << " moves " << setw(5) << moved
//                << (ok ? " OK" : " FAILED") << "\n";
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//
//    cout << "\n" << (numFailedInstances == 0 ? "All 20 instances OK" : "Some instances FAILED") << "\n";
//    return 0;
//}
