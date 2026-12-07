#include "GeneticHyperHeuristic.h"
#include <algorithm>
#include <iostream>

GeneticHyperHeuristic::GeneticHyperHeuristic(Instance& instance, Config& config)
    : config(config), rng(config.seed), checker(instance), initializer(instance, checker),
      evaluator(instance), operators(instance, checker) {
    this->instance = &instance;
    this->allowedOps = this->config.getOperators();
}

Individual GeneticHyperHeuristic::run() {
    uniform_real_distribution<double> coin(0.0, 1.0);
    int ps = config.populationSize;
    history.clear();

    // Start: PS greedy timetables with random operator sequences
    vector<Individual> population;
    for (int i = 0; i < ps; i++) {
        Schedule schedule(*instance);
        initializer.build(schedule, rng);
        Individual ind(schedule);
        for (int k = 0; k < config.llInit; k++) {
            ind.ops.push_back(randomOp());
        }
        ind.fitness = evaluator.evaluate(ind.schedule);
        population.push_back(ind);
    }
    int bestIndex = 0;
    for (int i = 1; i < ps; i++) {
        if (population[i].fitness < population[bestIndex].fitness) {
            bestIndex = i;
        }
    }
    Individual best = population[bestIndex];
    history.push_back(best.fitness);

    for (int iteration = 0; iteration < config.iterations; iteration++) {
        int ll = (int)(config.llInit - (config.llInit - config.llTarget) * (double)iteration / config.iterations);
        if (ll < 1) {
            ll = 1;
        }

        vector<Individual> children;
        for (int k = 0; k < ps - 1; k++) {
            int a = tournament(population);
            int b = tournament(population);
            vector<int> opsA(population[a].ops.begin(), population[a].ops.begin() + min(ll, (int)population[a].ops.size()));
            vector<int> opsB(population[b].ops.begin(), population[b].ops.begin() + min(ll, (int)population[b].ops.size()));

            vector<int> ops = opsA;
            if (opsA.size() != 1 && opsB.size() != 1) {
                if (coin(rng) < config.crossoverRate && opsA.size() > 2 && opsB.size() > 2) {
                    ops = crossover(opsA, opsB);
                }
                else {
                    mutate(ops);
                }
                if (coin(rng) < config.mutationRate) {
                    mutate(ops);
                }
            }
            else {
                ops[0] = randomOp();
            }

            Individual child(population[a].schedule);
            child.ops = ops;
            for (int op : ops) {
                operators.apply(op, child.schedule, rng);
            }
            child.fitness = evaluator.evaluate(child.schedule);
            children.push_back(child);
        }

        // elitism: the best of the old population survives as it is
        int elite = 0;
        for (int i = 1; i < ps; i++) {
            if (population[i].fitness < population[elite].fitness) {
                elite = i;
            }
        }
        children.push_back(population[elite]);
        population = children;

        for (Individual& ind : population) {
            if (ind.fitness < best.fitness) {
                best = ind;
            }
        }
        history.push_back(best.fitness);
        if (config.verbose) {
            cout << "iteration " << iteration + 1 << "  LL " << ll << "  best F " << best.fitness << "\n";
        }
    }
    return best;
}

// k = 5 different individuals (fewer if PS < 5); the one with the lowest F wins
int GeneticHyperHeuristic::tournament(vector<Individual>& population) {
    vector<int> indices;
    for (int i = 0; i < (int)population.size(); i++) {
        indices.push_back(i);
    }
    shuffle(indices.begin(), indices.end(), rng);
    int k = min(5, (int)population.size());
    int winner = indices[0];
    for (int i = 1; i < k; i++) {
        if (population[indices[i]].fitness < population[winner].fitness) {
            winner = indices[i];
        }
    }
    return winner;
}

// Two different cut points p1 < p2 in 1..n-1; the middle part comes from b, the rest from a
vector<int> GeneticHyperHeuristic::crossover(vector<int>& a, vector<int>& b) {
    int n = (int)min(a.size(), b.size());
    int p1 = 1 + rng() % (n - 1);
    int p2 = 1 + rng() % (n - 1);
    while (p2 == p1) {
        p2 = 1 + rng() % (n - 1);
    }
    if (p1 > p2) {
        swap(p1, p2);
    }
    vector<int> child = a;
    for (int i = p1; i < p2; i++) {
        child[i] = b[i];
    }
    return child;
}

void GeneticHyperHeuristic::mutate(vector<int>& ops) {
    ops[rng() % ops.size()] = randomOp();
}
