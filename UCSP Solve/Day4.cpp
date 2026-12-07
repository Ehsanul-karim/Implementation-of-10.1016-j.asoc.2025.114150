//#include <chrono>
//#include <iomanip>
//#include <iostream>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#include "ConstraintChecker.h"
//#include "GreedyInitializer.h"
//#include "Evaluator.h"
//#include "ObjectiveBreakdown.h"
//#include "Operators.h"
//
//using namespace std;
//
//// Day 4 check:
////   1. every operator, called many times in a row, keeps the timetable valid (validate() is empty,
////      the lookup tables agree, every block is still placed)
////   2. one call of each greedy operator from the same start timetable, averaged over 100 tries,
////      moves its own term the right way: F1 and F6 go down, F3, F4, F5 go up (they enter F with a minus)
//// Usage: "UCSP Solve.exe" [dataRoot] [instanceId] [calls]
//int main(int argc, char* argv[]) {
//    string dataRoot = argc > 1 ? argv[1] : "../data";
//    int instanceId = argc > 2 ? stoi(argv[2]) : 11;
//    int calls = argc > 3 ? stoi(argv[3]) : 1000;
//
//    try {
//        InstanceLoader loader(dataRoot);
//        Instance instance = loader.load(instanceId);
//        Schedule start(instance);
//        ConstraintChecker checker(instance);
//        GreedyInitializer initializer(instance, checker);
//        Evaluator evaluator(instance);
//        Operators operators(instance, checker);
//        mt19937 rng(1);
//        initializer.build(start, rng);
//        ObjectiveBreakdown startBreakdown = evaluator.breakdown(start);
//        double startF = startBreakdown.getValue();
//        cout << "Instance " << instanceId << ", start F = " << startF << "\n\n";
//
//        cout << "1. " << calls << " calls in a row\n";
//        cout << left << setw(22) << "operator" << setw(10) << "invalid" << setw(12) << "F after" << "ms/call\n";
//        for (int op = 0; op < NUM_OPERATORS; op++) {
//            Schedule schedule = start;
//            int invalid = 0;
//            auto t0 = chrono::steady_clock::now();
//            for (int i = 0; i < calls; i++) {
//                operators.apply(op, schedule, rng);
//                if (!checker.validate(schedule).empty() || !schedule.isConsistent() ||
//                    schedule.getNumPlaced() != schedule.getNumBlocks()) {
//                    invalid++;
//                }
//            }
//            double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count() / calls;
//            cout << setw(22) << OPERATOR_NAMES[op] << setw(10) << invalid << setw(12) << evaluator.evaluate(schedule)
//                 << ms << "\n";
//        }
//
//        // the term each greedy operator works on (-1 = none)
//        const int ownTerm[NUM_OPERATORS] = { -1, 0, -1, -1, 0, 5, 4, 3, 2, -1 };
//        int tries = 100;
//        cout << "\n2. one call from the start, mean of " << tries << " tries\n";
//        cout << setw(22) << "operator" << setw(12) << "dF" << setw(22) << "own term" << "d(own term)\n";
//        for (int op = 0; op < NUM_OPERATORS; op++) {
//            double dF = 0;
//            double dTerm = 0;
//            for (int k = 0; k < tries; k++) {
//                Schedule schedule = start;
//                operators.apply(op, schedule, rng);
//                ObjectiveBreakdown breakdown = evaluator.breakdown(schedule);
//                dF += breakdown.getValue() - startF;
//                if (ownTerm[op] >= 0) {
//                    dTerm += breakdown.getMeanNorm(ownTerm[op]) - startBreakdown.getMeanNorm(ownTerm[op]);
//                }
//            }
//            cout << setw(22) << OPERATOR_NAMES[op] << setw(12) << dF / tries
//                 << setw(22) << (ownTerm[op] >= 0 ? TERM_NAMES[ownTerm[op]] : "-") << dTerm / tries << "\n";
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//    return 0;
//}
