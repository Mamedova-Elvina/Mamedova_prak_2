#include "genetic.h"

int N_global, C_global;
vector<pair<int, int>> data_global;

int pop_size = 100;
int max_gen = 500;
double mut_prob = 0.05;

void compute(individual& ind) {
    ind.weight = 0;
    ind.value = 0;
    for (int i = 0; i < N_global; i++) {
        if (ind.genes[i] == 1) {
            ind.weight += data_global[i].first;
            ind.value += data_global[i].second;
        }
    }
    if (ind.weight > C_global) {
        ind.fitness = 0;
    }
    else {
        ind.fitness = ind.value;
    }
}

individual random_ind() {
    individual ind;
    ind.genes.resize(N_global);
    for (int i = 0; i < N_global; i++) {
        ind.genes[i] = rand() % 2;
    }
    compute(ind);
    return ind;
}

individual select(vector<individual>& pop) {
    int x = rand() % pop_size;
    int y = rand() % pop_size;
    return (pop[x].fitness > pop[y].fitness) ? pop[x] : pop[y];
}

individual crossover(individual& p1, individual& p2) {
    individual child;
    child.genes.resize(N_global);
    int point = rand() % N_global;
    for (int i = 0; i < point; i++) {
        child.genes[i] = p1.genes[i];
    }
    for (int i = point; i < N_global; i++) {
        child.genes[i] = p2.genes[i];
    }
    compute(child);
    return child;
}

void mutate(individual& ind) {
    for (int i = 0; i < N_global; i++) {
        if ((rand() / (double)RAND_MAX) < mut_prob) {
            ind.genes[i] = 1 - ind.genes[i];
        }
    }
    compute(ind);
}

void solve_genetic(int N, int C, vector<pair<int, int>>& data) {
    N_global = N;
    C_global = C;
    data_global = data;

    srand(time(NULL));

    vector<individual> population(pop_size);
    for (int i = 0; i < pop_size; i++) {
        population[i] = random_ind();
    }

    for (int gen = 0; gen < max_gen; gen++) {
        vector<individual> new_pop;

        int best_idx = 0;
        for (int i = 1; i < pop_size; i++) {
            if (population[i].fitness > population[best_idx].fitness) {
                best_idx = i;
            }
        }
        new_pop.push_back(population[best_idx]);

        while (new_pop.size() < pop_size) {
            individual parent1 = select(population);
            individual parent2 = select(population);
            individual child = crossover(parent1, parent2);
            mutate(child);
            new_pop.push_back(child);
        }

        population = new_pop;
    }

    int best_idx = 0;
    for (int i = 1; i < pop_size; i++) {
        if (population[i].fitness > population[best_idx].fitness) {
            best_idx = i;
        }
    }

    individual& best = population[best_idx];
    cout << best.weight << " ";
    for (int i = 0; i < N; i++) {
        cout << best.genes[i];
        if (i != N - 1) cout << " ";
    }
    cout << endl;
}