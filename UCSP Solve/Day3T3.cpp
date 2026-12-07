//#include <filesystem>
//#include <iostream>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#include "ConstraintChecker.h"
//#include "GreedyInitializer.h"
//#include "Evaluator.h"
//#include "ObjectiveBreakdown.h"
//#include "TimetableWriter.h"

//using namespace std;

//// Day 3 Task 3 check: dump greedy timetables for the Python harness.
//// For every instance, numSeeds seeds (default 2, Task 4 uses 20): build, then write
////   <results>/inst<id>_seed<s>.csv   the timetable
//// Usage: "UCSP Solve.exe" [dataRoot] [results] [numSeeds]
////   <results>/cpp_objective.csv      the C++ scores of all timetables
//// Then run:  python tools/check_objective.py <results>
//int main(int argc, char* argv[]) {
//    string dataRoot = argc > 1 ? argv[1] : "../data";
//    string results = argc > 2 ? argv[2] : "../results/day3";
//    int numSeeds = argc > 3 ? stoi(argv[3]) : 2;

//    try {
//        filesystem::create_directories(results);
//        string objectivePath = results + "/cpp_objective.csv";
//        TimetableWriter::startObjectiveFile(objectivePath);

//        InstanceLoader loader(dataRoot);
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            Schedule schedule(instance);
//            ConstraintChecker checker(instance);
//            GreedyInitializer initializer(instance, checker);
//            Evaluator evaluator(instance);

//            for (int seed = 1; seed <= numSeeds; seed++) {
//                mt19937 rng(seed);
//                initializer.build(schedule, rng);
//                string name = "inst" + to_string(id) + "_seed" + to_string(seed);
//                TimetableWriter::writeTimetable(results + "/" + name + ".csv", instance, schedule);
//                ObjectiveBreakdown breakdown = evaluator.breakdown(schedule);
//                TimetableWriter::appendObjective(objectivePath, name, breakdown);
//                cout << name << "  F = " << breakdown.getValue() << "\n";
//            }
//        }
//        cout << "\nWrote " << 20 * numSeeds << " timetables to " << results
//             << "\nNext: python tools/check_objective.py " << results << "\n";
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//    return 0;
//}
