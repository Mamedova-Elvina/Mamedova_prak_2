#include "genetic.h"

int main() {
    int N, C;
    cin >> N >> C;

    vector<pair<int, int>> data(N);
    for (int i = 0; i < N; i++) {
        cin >> data[i].first >> data[i].second;
    }

    solve_genetic(N, C, data);

    return 0;
}