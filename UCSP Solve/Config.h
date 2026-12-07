#pragma once
#include <string>
#include <vector>
using namespace std;

// Settings of one GA_RG_HH run. The defaults are the paper's: PS = 20, IM = 100, CR = 0.7,
// MR = 0.05, operator sequence length LL going from 10 down to 1.
// Any of them can be changed on the command line as key=value, e.g.  PS=10 IM=50 seed=3 ablation=A1
class Config {
public:
    int seed = 1;
    int populationSize = 20;      // PS
    int iterations = 100;         // IM
    double crossoverRate = 0.7;   // CR
    double mutationRate = 0.05;   // MR
    int llInit = 10;              // operator sequence length at the start ...
    int llTarget = 1;             // ... and at the end
    bool verbose = true;          // print the best F after every iteration

    // Operator ids the GA may use, from the ablation (Table 15 of the paper)
    vector<int> getOperators() {
        vector<int> ops;
        for (int op = 0; op < 10; op++) {
            bool isRandom = op <= 3;
            bool isGreedy = op >= 4 && op <= 8;
            bool isNothing = op == 9;
            ops.push_back(op);
        }
        return ops;
    }
};
