#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, K;
int c[100][100];
int x[100] = {0};
int cmin = 99999;
int load = 0;
int fmin = 99999;
int f = 0;
bool visit[100] = {false};

bool check(int v) {
    if (visit[v] == true) return false;
    if (v > n) {
        if (visit[v - n] == false) return false;
    } else {
        if (load + 1 > K) return false;
    }
    return true;
}

void Try(int k) {
    for (int v = 1; v <= 2*n; v++) {
        if (check(v)) {
            x[k] = v;
            f = f + c[x[k-1]][v];
            visit[v] = true;
            if (v <= n) load++;
            else load--;

            if (k == 2*n) {
                if (f + c[v][0] < fmin) fmin = f + c[v][0];
            } else {
                if (f + (2*n + 1 - k) * cmin < fmin) Try(k+1);
            }

            f = f - c[x[k-1]][v];
            visit[v] = false;
            if (v <= n) load--;
            else load++;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> K;
    for (int i = 0; i <= 2*n; i++) {
        for (int j = 0; j <= 2*n; j++) {
            cin >> c[i][j];
            if (i != j && c[i][j] < cmin) cmin = c[i][j];
        }
    }

    Try(1);

    cout << fmin << endl;
    return 0;
}