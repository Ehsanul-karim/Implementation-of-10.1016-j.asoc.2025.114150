//#include <chrono>
//#include <iostream>
//#include <string>
//#include "InstanceLoader.h"
//#include "Config.h"
//#include "GeneticHyperHeuristic.h"
//#include "ConstraintChecker.h"
//#include "Evaluator.h"
//#include "ObjectiveBreakdown.h"
//
//using namespace std;
//
//// Day 5 check: one GA_RG_HH run on one instance. The best F must never go up.
////   Instance 1,  IM=10  : quick look
////   Instance 11, IM=100 : the paper reports a mean of -0.3742
//// Usage: "UCSP Solve.exe" [dataRoot] [instanceId] [key=value ...]   e.g.  ../data 11 PS=20 IM=100 seed=1
//int main(int argc, char* argv[]) {
//    string dataRoot = argc > 1 ? argv[1] : "../data";
//    int instanceId = argc > 2 ? stoi(argv[2]) : 1;
//    Config config;
//    for (int i = 3; i < argc; i++) {
//        if (!config.read(argv[i])) {
//            cout << "Unknown setting: " << argv[i] << "\n";
//            return 1;
//        }
//    }
//
//    try {
//        InstanceLoader loader(dataRoot);
//        Instance instance = loader.load(instanceId);
//        instance.printSummary();
//
//        auto t0 = chrono::steady_clock::now();
//        GeneticHyperHeuristic ga(instance, config);
//        Individual best = ga.run();
//        double seconds = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
//
//        vector<double>& history = ga.getHistory();
//        bool neverUp = true;
//        for (int i = 1; i < (int)history.size(); i++) {
//            if (history[i] > history[i - 1]) {
//                neverUp = false;
//            }
//        }
//        cout << "\nstart F " << history.front() << "  ->  best F " << best.fitness
//             << "   (" << seconds << " s, best F never went up: " << (neverUp ? "yes" : "NO") << ")\n";
//        cout << "best operator sequence:";
//        for (int op : best.ops) {
//            cout << " " << op;
//        }
//        cout << "\n\n";
//
//        // the final timetable must still satisfy every hard rule
//        ConstraintChecker checker(instance);
//        cout << "hard rules broken: " << checker.validate(best.schedule).size()
//             << "   blocks placed: " << best.schedule.getNumPlaced() << " / " << best.schedule.getNumBlocks()
//             << "   rooms used: " << best.schedule.getNumRoomsUsed() << "\n\n";
//
//        Evaluator evaluator(instance);
//        ObjectiveBreakdown breakdown = evaluator.breakdown(best.schedule);
//        breakdown.print();
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//    return 0;
//}
