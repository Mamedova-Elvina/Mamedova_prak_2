#ifndef GENETIC_H
#define GENETIC_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
using namespace std;

struct individual {
    vector<int> genes;
    int value;
    int weight;
    int fitness;
};

void solve_genetic(int N, int C, vector<pair<int, int>>& data);

#endif