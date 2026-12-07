#pragma once
#include <random>
#include <vector>
#include "Config.h"
#include "ConstraintChecker.h"
#include "Evaluator.h"
#include "GreedyInitializer.h"
#include "Instance.h"
#include "Operators.h"
#include "Schedule.h"
using namespace std;

// One member of the population: a sequence of operator ids, the timetable it led to, and its F.
class Individual {
public:
    Individual(Schedule& schedule) : schedule(schedule) {
    }
    vector<int> ops;
    Schedule schedule;
    double fitness = 0;
};

// GA_RG_HH, the high level of the hyper-heuristic, as in GA_RG_HH() of the authors' code:
//
//   start : PS greedy timetables, each with a random sequence of LL_init operator ids
//   repeat IM times:
//     LL = int(LL_init - (LL_init - LL_target) * iteration / IM)       (linear decay)
//     PS - 1 children: pick parents a and b by tournament (k = 5), cut both sequences to LL,
//       with probability CR two-point crossover of a and b, otherwise one-point mutation of a,
//       then with probability MR one more mutation. Sequences of length 1 get one random op.
//       The child = parent a's timetable with the child's operators applied in order.
//     + the best individual of the old population (elitism)
// Lower F is better.
class GeneticHyperHeuristic {
public:
    GeneticHyperHeuristic(Instance& instance, Config& config);

    Individual run();                 // returns the best individual found
    vector<double>& getHistory() {    // best F at the start and after each iteration
        return history;
    }

private:
    int tournament(vector<Individual>& population);   // index of the winner
    vector<int> crossover(vector<int>& a, vector<int>& b);
    void mutate(vector<int>& ops);
    int randomOp() {
        return allowedOps[rng() % allowedOps.size()];
    }

    Instance* instance;
    Config config;
    mt19937 rng;
    ConstraintChecker checker;
    GreedyInitializer initializer;
    Evaluator evaluator;
    Operators operators;
    vector<int> allowedOps;
    vector<double> history;
};
