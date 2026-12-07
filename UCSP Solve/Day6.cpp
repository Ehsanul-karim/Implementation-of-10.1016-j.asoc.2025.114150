#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "InstanceLoader.h"
#include "Config.h"
#include "GeneticHyperHeuristic.h"
#include "Evaluator.h"
#include "ObjectiveBreakdown.h"
#include "TimetableWriter.h"

using namespace std;

int main(int argc, char* argv[]) {
    string dataRoot = "../data";
    string resultsRoot = "../results";
    int first = 1;
    int last = 20;
    int numSeeds = 1;
    Config config;
    config.verbose = false;

    try {
        string folder = resultsRoot + "/";
        filesystem::create_directories(folder);
        string resultsPath = folder + "/results.csv";
        string convergencePath = folder + "/convergence.csv";
        bool newFiles = !filesystem::exists(resultsPath);
        ofstream results(resultsPath, ios::app);
        ofstream convergence(convergencePath, ios::app);
        if (newFiles) {
            results << "instance,seed,F,seconds,PS,IM";
            for (int t = 1; t <= NUM_TERMS; t++) results << ",n" << t;
            for (int t = 1; t <= NUM_TERMS; t++) results << ",r" << t;
            results << "\n";
            convergence << "instance,seed,iteration,best\n";
        }
        results.precision(10);
        convergence.precision(10);

        InstanceLoader loader(dataRoot);
        for (int id = first; id <= last; id++) {
            Instance instance = loader.load(id);
            Evaluator evaluator(instance);
            for (int seed = 1; seed <= numSeeds; seed++) {
                config.seed = seed;
                auto t0 = chrono::steady_clock::now();
                GeneticHyperHeuristic ga(instance, config);
                Individual best = ga.run();
                double seconds = chrono::duration<double>(chrono::steady_clock::now() - t0).count();

                ObjectiveBreakdown breakdown = evaluator.breakdown(best.schedule);
                results << id << "," << seed << "," << best.fitness << "," << seconds << ","
                        << config.populationSize << "," << config.iterations;
                for (double v : breakdown.getAuthorsDetail()) {
                    results << "," << v;
                }
                results << "\n";
                vector<double>& history = ga.getHistory();
                for (int it = 0; it < (int)history.size(); it++) {
                    convergence << id << "," << seed << "," << it << "," << history[it] << "\n";
                }
                results.flush();
                convergence.flush();
                TimetableWriter::writeTimetable(folder + "/inst" + to_string(id) + "_seed" + to_string(seed) + ".csv",
                                                instance, best.schedule);
                cout << "instance " << id << " seed " << seed << "  F = " << best.fitness
                     << "  (" << seconds << " s)\n";
            }
        }
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
