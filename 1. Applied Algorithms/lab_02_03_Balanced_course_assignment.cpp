#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int m,n;
vector<vector<bool>> can_teach;
vector<vector<bool>> conflict;
vector<int> current_load;
vector<int> assigned;
int best_max;

bool isValid(int t, int c) {
    if (!can_teach[t][c]) return false;

    for (int i = 0; i < c; i++) {
        if (assigned[i] == t && conflict[i][c]) return false;
    }

    return true;
}

void Try(int c) {
    if (c == n) {
        int current_max = 0;
        for (int i = 0; i < m; i++) {
            current_max = max(current_max, current_load[i]);
        }
        best_max = min(current_max, best_max);
        return;
    }

    for (int t = 0; t < m; t++) {
        if (isValid(t, c)) {
            if (current_load[t] + 1 >= best_max) continue;

            current_load[t]++;
            assigned[c] = t;

            Try(c + 1);

            current_load[t]--;
            assigned[c] = -1;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> m >> n;

    can_teach.assign(m, vector<bool>(n, false));
    conflict.assign(n, vector<bool>(n, false));

    for (int i = 0; i < m; i++) {
        int num_course;
        cin >> num_course;
        for (int j = 0; j < num_course; j++) {
            int id_coures;
            cin >> id_coures;
            can_teach[i][id_coures - 1] = true;
        }
    }

    int k;
    cin >> k;
    for (int i = 0; i < k; i++) {
        int c1, c2;
        cin >> c1 >> c2;
        conflict[c1 - 1][c2 - 1] = true;
        conflict[c2 - 1][c1 - 1] = true;
    }

    best_max = n + 1;
    current_load.assign(m, 0);
    assigned.assign(n, -1);

    Try(0);

    if (best_max == n + 1) {
        cout << -1 << endl;
    } else {
        cout << best_max << endl;
    }

    return 0;
}
