#include <iostream>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    long long prefix[1005][1005] = {};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int x;
            cin >> x;

            prefix[i][j] = prefix[i - 1][j] + prefix[i][j - 1] - prefix[i - 1][j - 1] + x;
        }
    }

    int q;
    cin >> q;

    for (int i = 1; i <= q; i++) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;

        long long ans = prefix[r2][c2] - prefix[r1 - 1][c2] - prefix[r2][c1 - 1] + prefix[r1 - 1][c1 - 1];

        cout << ans << endl;
    }

    return 0;
}
