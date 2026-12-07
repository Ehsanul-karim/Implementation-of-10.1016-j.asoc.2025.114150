//#include <chrono>
//#include <iostream>
//#include <iomanip>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#include "ConstraintChecker.h"
//#include "GreedyInitializer.h"
//#define DISPLAY_Instance(item) for(int q=0; q<instance.get##item().size(); q++)  instance.get##item()[q].print();

//using namespace std;

//// Day 2 Task 3 check: does GreedyInitializer always build a full, valid timetable?
//// Every instance is built with 5 different seeds. For each timetable:
////   - every block placed?              (getNumPlaced == getNumBlocks)
////   - no broken rule?                  (validate() is empty)
////   - bookkeeping right?               (isConsistent())
//int main(int argc, char* argv[]) {
//    string dataRoot = "../data";
//    if (argc > 1) {
//        dataRoot = argv[1];
//    }

//    InstanceLoader loader(dataRoot);
//    int numSeeds = 5;
//    int numFailedInstances = 0;
//    try {
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            Schedule schedule(instance);
//            ConstraintChecker checker(instance);
//            GreedyInitializer initializer(instance, checker);

//            if (id == 1) {
//                // The placing order: more classes first, ties in file order
//                cout << "Placing order of " << instance.getName() << " (task id : number of classes):\n  ";
//                vector<int>& order = initializer.getTaskOrder(0);
//                for (int i = 0; i < (int)order.size(); i++) {
//                    CourseTask& task = instance.getTasks()[order[i]];
//                    cout << task.getId() << ":" << task.getNumClasses() << " ";
//                }
//                cout << "\n\n";
//            }

//            int numOk = 0;
//            int totalRestarts = 0;
//            int minRooms = 1000000;
//            int maxRooms = 0;
//            double totalMs = 0;
//            for (int seed = 1; seed <= numSeeds; seed++) {
//                mt19937 rng(seed);
//                auto start = chrono::steady_clock::now();
//                int restarts = initializer.build(schedule, rng);
//                auto end = chrono::steady_clock::now();
//                totalMs += chrono::duration<double, milli>(end - start).count();
//                totalRestarts += restarts;

//                vector<string> problems = checker.validate(schedule);
//                bool full = schedule.getNumPlaced() == schedule.getNumBlocks();
//                if (full && problems.empty() && schedule.isConsistent()) {
//                    numOk++;
//                }
//                else {
//                    cout << "  seed " << seed << ": placed " << schedule.getNumPlaced() << " / "
//                         << schedule.getNumBlocks() << ", " << problems.size() << " problems\n";
//                    for (int p = 0; p < (int)problems.size() && p < 5; p++) {
//                        cout << "    " << problems[p] << "\n";
//                    }
//                }

//                int rooms = schedule.getNumRoomsUsed();
//                minRooms = min(minRooms, rooms);
//                maxRooms = max(maxRooms, rooms);

//                if (id == 1 && seed == 1) {
//                    schedule.printClassWeek(instance.getTasks()[0].getClasses()[0]);
//                    cout << "\n";
//                }
//            }

//            if (numOk != numSeeds) {
//                numFailedInstances++;
//            }
//            cout << left << setw(12) << instance.getName()
//                 << " blocks " << setw(5) << schedule.getNumBlocks()
//                 << " valid " << numOk << "/" << numSeeds
//                 << "  restarts " << setw(4) << totalRestarts
//                 << " rooms used " << setw(3) << minRooms << "-" << setw(4) << maxRooms
//                 << " avg ms " << fixed << setprecision(1) << totalMs / numSeeds
//                 << (numOk == numSeeds ? "  OK" : "  FAILED") << "\n";
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }

//    cout << "\n" << (numFailedInstances == 0 ? "All 20 instances OK" : "Some instances FAILED") << "\n";
//    return 0;
//}
