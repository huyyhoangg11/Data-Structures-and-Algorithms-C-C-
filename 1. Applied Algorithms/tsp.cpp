#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> d(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> d[i][j];

    const int INF = 1e9;   // dp[mask][i]: chi phí nhỏ nhất đi từ 0, thăm đúng các đỉnh trong mask, kết thúc tại i
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;                              // bắt đầu tại đỉnh 0, mask = {0}

    for (int mask = 1; mask < (1 << n); mask++) {
        if (!(mask & 1)) continue;             // mask luôn chứa đỉnh 0
        for (int i = 0; i < n; i++) {
            if (!(mask >> i & 1) || dp[mask][i] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask >> j & 1) continue;   // j đã thăm rồi
                int nmask = mask | (1 << j);
                dp[nmask][j] = min(dp[nmask][j], dp[mask][i] + d[i][j]);
            }
        }
    }

    int full = (1 << n) - 1, ans = INF;
    for (int i = 1; i < n; i++)                // đi xong rồi quay về 0
        if (dp[full][i] != INF)
            ans = min(ans, dp[full][i] + d[i][0]);

    cout << ans << "\n";
    return 0;
}