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

//using namespace std;

//// Day 3 Task 2 check: ObjectiveBreakdown.
//// For every instance, one greedy timetable (seed 1):
////   - breakdown().getValue() must equal evaluate()
////   - every college value in the breakdown must equal evaluateFile()
//// Prints the full table for Instance 1 (one college) and Instance 12 (two colleges), and the
//// authors' averaged "detail" (normalised terms) for every instance.
//int main(int argc, char* argv[]) {
//    string dataRoot = argc > 1 ? argv[1] : "../data";
//    bool allOk = true;

//    try {
//        InstanceLoader loader(dataRoot);
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            Schedule schedule(instance);
//            ConstraintChecker checker(instance);
//            GreedyInitializer initializer(instance, checker);
//            Evaluator evaluator(instance);
//            mt19937 rng(1);
//            initializer.build(schedule, rng);

//            ObjectiveBreakdown b = evaluator.breakdown(schedule);
//            bool ok = b.getValue() == evaluator.evaluate(schedule) &&
//                      b.getNumColleges() == instance.getNumFiles();
//            vector<double> raw, norm;
//            for (int f = 0; f < instance.getNumFiles(); f++) {
//                ok = ok && b.getCollegeValue(f) == evaluator.evaluateFile(schedule, f, raw, norm);
//            }
//            allOk = allOk && ok;

//            if (id == 1 || id == 12) {
//                cout << instance.getName() << ", seed 1\n";
//                b.print();
//                cout << "\n";
//            }
//            if (id == 1) {
//                cout << left << setw(12) << "instance" << setw(10) << "F";
//                for (int k = 0; k < NUM_TERMS; k++) {
//                    cout << setw(9) << ("n" + to_string(k + 1));
//                }
//                cout << "\n";
//            }
//            vector<double> detail = b.getAuthorsDetail();
//            cout << left << setw(12) << instance.getName() << fixed << setprecision(4) << setw(10) << b.getValue();
//            for (int k = 0; k < NUM_TERMS; k++) {
//                cout << setw(9) << detail[k];
//            }
//            cout << (ok ? "OK" : "FAILED") << "\n";
//            cout.unsetf(ios::fixed);
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }

//    cout << "\n" << (allOk ? "All 20 instances OK" : "Some instances FAILED") << "\n";
//    return 0;
//}
