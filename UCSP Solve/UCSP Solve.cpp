//#include <iostream>
//#include <random>
//#include <string>
//#include "InstanceLoader.h"
//#include "Schedule.h"
//#include "ConstraintChecker.h"
//#include "GreedyInitializer.h"
//#include "Evaluator.h"
//#include "ObjectiveBreakdown.h"
//
//using namespace std;
//
//// Loads one instance, builds a greedy starting timetable and prints its objective.
//// Usage: "UCSP Solve.exe" [dataRoot] [instanceId] [seed]
//// The checks of each day are kept, commented out, in Day1.cpp ... Day3T3.cpp.
//int main(int argc, char* argv[]) {
//    string dataRoot = "../data";
//    int instanceId = argc > 1 ? stoi(argv[1]) : 1;
//    int seed = 1;
//
//    try {
//        InstanceLoader loader(dataRoot);
//        Instance instance = loader.load(instanceId);
//        instance.printSummary();
//
//        Schedule schedule(instance);
//        ConstraintChecker checker(instance);
//        GreedyInitializer initializer(instance, checker);
//        Evaluator evaluator(instance);
//        mt19937 rng(seed);
//        initializer.build(schedule, rng);
//        schedule.printSummary();
//
//        ObjectiveBreakdown breakdown = evaluator.breakdown(schedule);
//        breakdown.print();
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//    return 0;
//}
