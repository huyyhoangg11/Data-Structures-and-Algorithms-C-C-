#include <iostream>
#include <algorithm>

using namespace std;

int st[100005][20];

int main () {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> st[i][0];
    }

    for (int j = 1; 1 << j <= n; j++) {
        for (int i = 0; i + (1 << j) - 1 < n; i++ ) {
            st[i][j] = min(st[i][j-1], st[i + (1 << (j-1))][j-1]);
        }
    }

    int m;
    cin >> m;

    long long sum = 0;

    for (int q = 0; q < m; q++) {
        int i, j;
        cin >> i >> j;

        int k = __lg(j - i + 1);

        int rmq = min (st[i][k], st[j - (1 << k) + 1][k]);
        sum += rmq;
    }
    cout << sum << endl;
    return 0;
}