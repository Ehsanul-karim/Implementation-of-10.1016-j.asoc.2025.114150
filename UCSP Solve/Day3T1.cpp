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

//using namespace std;

//// Day 3 Task 1 check: score greedy timetables with the Evaluator.
//// For every instance, 5 seeds: build, validate, evaluate. Prints the mean F and the
//// mean normalised value of each term (averaged over colleges), and the time of one evaluate().
////   - every timetable must be valid
////   - n1..n6 must lie in [0, 1]. n7 has no such range: the authors compare the rooms of
////     ALL colleges with bounds made from ONE college's task count, so it can pass 1.
//// The match with the authors' Python is checked in Task 4.
//int main(int argc, char* argv[]) {
//    string dataRoot = argc > 1 ? argv[1] : "../data";
//    int numSeeds = 5;
//    bool allOk = true;

//    cout << left << setw(12) << "instance" << setw(10) << "F mean"
//         << setw(9) << "n1" << setw(9) << "n2" << setw(9) << "n3" << setw(9) << "n4"
//         << setw(9) << "n5" << setw(9) << "n6" << setw(9) << "n7" << "eval ms\n";
//    try {
//        InstanceLoader loader(dataRoot);
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            Schedule schedule(instance);
//            ConstraintChecker checker(instance);
//            GreedyInitializer initializer(instance, checker);
//            Evaluator evaluator(instance);
//            int numFiles = instance.getNumFiles();

//            double sumF = 0;
//            double evalMs = 0;
//            vector<double> meanNorm(NUM_TERMS, 0);
//            bool ok = true;
//            for (int seed = 1; seed <= numSeeds; seed++) {
//                mt19937 rng(seed);
//                initializer.build(schedule, rng);
//                if (!checker.validate(schedule).empty() || schedule.getNumPlaced() != schedule.getNumBlocks()) {
//                    ok = false;
//                }

//                auto start = chrono::steady_clock::now();
//                double F = evaluator.evaluate(schedule);
//                auto end = chrono::steady_clock::now();
//                evalMs += chrono::duration<double, milli>(end - start).count();
//                sumF += F;

//                vector<double> raw, norm;
//                for (int f = 0; f < numFiles; f++) {
//                    evaluator.evaluateFile(schedule, f, raw, norm);
//                    for (int k = 0; k < NUM_TERMS; k++) {
//                        if (k < 6 && (norm[k] < 0 || norm[k] > 1)) {
//                            cout << "  " << instance.getName() << " seed " << seed << " file " << f
//                                 << ": n" << k + 1 << " = " << norm[k] << " out of range\n";
//                            ok = false;
//                        }
//                        meanNorm[k] += norm[k] / (numFiles * numSeeds);
//                    }
//                }
//            }

//            allOk = allOk && ok;
//            cout << left << setw(12) << instance.getName() << fixed << setprecision(4)
//                 << setw(10) << sumF / numSeeds;
//            for (int k = 0; k < NUM_TERMS; k++) {
//                cout << setw(9) << meanNorm[k];
//            }
//            cout << setprecision(2) << evalMs / numSeeds << (ok ? "  OK" : "  FAILED") << "\n";
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }

//    cout << "\n" << (allOk ? "All 20 instances OK" : "Some instances FAILED") << "\n";
//    return 0;
//}
