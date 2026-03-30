#include "branch_bound.h"

bool comp(thing x, thing y) {
    return x.dens > y.dens;
}

vector<thing> things;
vector<int> result;
int best_val = 0;
int best_weight = 0;
int N_global, C_global;

int estimate(int pos, int cur_w, int cur_val) {
    int remaining = C_global - cur_w;
    int bound_val = cur_val;

    for (int i = pos; i < N_global && remaining > 0; i++) {
        if (things[i].weight <= remaining) {
            remaining -= things[i].weight;
            bound_val += things[i].value;
        }
        else {
            bound_val += (int)(things[i].dens * remaining);
            break;
        }
    }
    return bound_val;
}

void search(int pos, int cur_w, int cur_val, vector<int>& chosen) {
    if (cur_w > C_global) return;

    if (pos == N_global) {
        if (cur_val > best_val) {
            best_val = cur_val;
            best_weight = cur_w;
            result = chosen;
        }
        return;
    }

    if (estimate(pos, cur_w, cur_val) <= best_val) return;

    chosen[things[pos].id] = 1;
    search(pos + 1, cur_w + things[pos].weight, cur_val + things[pos].value, chosen);

    chosen[things[pos].id] = 0;
    search(pos + 1, cur_w, cur_val, chosen);
}

void solve_branch_bound(int N, int C, vector<pair<int, int>>& input) {
    N_global = N;
    C_global = C;

    things.resize(N);
    for (int i = 0; i < N; i++) {
        things[i].weight = input[i].first;
        things[i].value = input[i].second;
        things[i].dens = (double)things[i].value / things[i].weight;
        things[i].id = i;
    }
    sort(things.begin(), things.end(), comp);

    vector<int> chosen(N, 0);
    search(0, 0, 0, chosen);

    cout << best_weight << " ";
    for (int i = 0; i < N; i++) {
        cout << result[i];
        if (i != N - 1) cout << " ";
    }
    cout << endl;
}