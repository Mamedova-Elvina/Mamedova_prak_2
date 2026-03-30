#include "branch_bound.h"

int main() {
    int N, C;
    cin >> N >> C;

    vector<pair<int, int>> input(N);
    for (int i = 0; i < N; i++) {
        cin >> input[i].first >> input[i].second;
    }

    solve_branch_bound(N, C, input);

    return 0;
}