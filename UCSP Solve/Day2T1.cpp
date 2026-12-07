//#include <iostream>
//#include <iomanip>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#define DISPLAY_Instance(item) for(int q=0; q<instance.get##item().size(); q++)  instance.get##item()[q].print();
//
//using namespace std;
//
//// TEST HELPER ONLY (Day 2 Task 1). Puts a block into a random free slot, in the first
//// free room of an allowed type. It checks the rules by hand here; ConstraintChecker
//// (Task 2) and GreedyInitializer (Task 3) will do this properly later.
//bool placeAnywhere(Schedule& schedule, Instance& instance, int block, mt19937& rng) {
//    CourseTask& task = instance.getTasks()[schedule.getBlockTask(block)];
//    int startSlot = rng() % SLOTS_PER_WEEK;
//
//    for (int i = 0; i < SLOTS_PER_WEEK; i++) {
//        int slot = (startSlot + i) % SLOTS_PER_WEEK;
//
//        // teacher and all classes must be free in this slot
//        if (schedule.isTeacherBusy(task.getTeacher(), slot)) {
//            continue;
//        }
//        bool classesFree = true;
//        for (int c : task.getClasses()) {
//            if (schedule.isClassBusy(c, slot)) {
//                classesFree = false;
//            }
//        }
//        if (!classesFree) {
//            continue;
//        }
//
//        // first free room of an allowed type
//        for (int type = 0; type < ROOM_TYPE_COUNT; type++) {
//            if (!task.allowsRoom(RoomType(type))) {
//                continue;
//            }
//            for (int room : instance.getRoomsOfType(RoomType(type))) {
//                if (schedule.isRoomFree(room, slot)) {
//                    schedule.place(block, room, slot);
//                    return true;
//                }
//            }
//        }
//    }
//    return false;
//}
//
//// Day 2 Task 1 check: does Schedule keep its bookkeeping right?
////   step 1: place every block                    -> isConsistent()?
////   step 2: 2000 random remove + place moves     -> still consistent, nothing lost?
////   step 3: clear()                              -> everything empty again?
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
//
//            // Step 1: place every block
//            int notPlaced = 0;
//            for (int b = 0; b < schedule.getNumBlocks(); b++) {
//                if (!placeAnywhere(schedule, instance, b, rng)) {
//                    notPlaced++;
//                }
//            }
//            bool step1 = schedule.isConsistent();
//            int placedAfterStep1 = schedule.getNumPlaced();
//            int roomsUsed = schedule.getNumRoomsUsed();
//
//            if (id == 1) {
//                schedule.printClassWeek(instance.getTasks()[0].getClasses()[0]);
//                cout << "\n";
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
//                if (placeAnywhere(schedule, instance, b, rng)) {
//                    moved++;
//                }
//                else {
//                    schedule.place(b, oldRoom, oldSlot);
//                }
//            }
//            bool step2 = schedule.isConsistent() && schedule.getNumPlaced() == placedAfterStep1;
//
//            // Step 3: empty it again
//            schedule.clear();
//            bool step3 = schedule.isConsistent() && schedule.getNumPlaced() == 0 && schedule.getNumRoomsUsed() == 0;
//
//            bool ok = step1 && step2 && step3;
//            if (!ok) {
//                numFailedInstances++;
//            }
//            cout << left << setw(12) << instance.getName()
//                << " blocks " << setw(5) << schedule.getNumBlocks()
//                << " placed " << setw(5) << placedAfterStep1
//                << " not placed " << setw(3) << notPlaced
//                << " rooms used " << setw(4) << roomsUsed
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
