#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T, D;
    cin >> N >> T >> D;

    vector<int> a(N + 1), t(N + 1);

    for (int i = 1; i <= N; ++i) cin >> a[i];
    for (int i = 1; i <= N; ++i) cin >> t[i];

    // -1 nghia la trang thai khong ton tai.
    vector<vector<int>> dp(N + 1, vector<int>(T + 1, -1));

    int answer = 0;

    for (int i = 1; i <= N; ++i) {
        if (t[i] > T) continue;

        // Bat dau hanh trinh tai tram i.
        dp[i][t[i]] = a[i];

        for (int j = max(1, i - D); j < i; ++j) {
            for (int time = t[i]; time <= T; ++time) {
                int previousTime = time - t[i];

                if (dp[j][previousTime] != -1) {
                    dp[i][time] = max(
                        dp[i][time],
                        dp[j][previousTime] + a[i]
                    );
                }
            }
        }

        for (int time = t[i]; time <= T; ++time) {
            answer = max(answer, dp[i][time]);
        }
    }

    cout << answer << '\n';

    return 0;
}
