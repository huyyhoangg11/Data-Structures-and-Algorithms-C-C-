#include <iostream>

using namespace std;

int st[21][1000005];
int lg2_[1000005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    for (int i = 0; i < n; i++) {
        cin >> st[0][i];
    }

    lg2_[1] = 0;
    for (int i = 2; i <= n; i++) {
        lg2_[i] = lg2_[i/2] + 1;
    }

    for (int k = 1; (1 << k) <= n; k++) {
        for (int i = 0; i + (1 << k) <= n; i++) {
            st[k][i] = min(st[k-1][i], st[k-1][i + (1 << (k - 1))]);
        }
    }

    int m;
    cin >> m;

    long long Q = 0;

    while (m--) {
        int i, j;
        cin >> i >> j;

        int len = j - i + 1;
        int k = lg2_[len];

        int minimum = min(st[k][i], st[k][j - (1 << k) + 1]);

        Q += minimum;
    }

    cout << Q << endl;
    return 0;
}