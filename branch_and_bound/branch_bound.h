#ifndef BRANCH_BOUND_H
#define BRANCH_BOUND_H

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct thing {
    int weight;
    int value;
    double dens;
    int id;
};

void solve_branch_bound(int N, int C, vector<pair<int, int>>& input);

#endif