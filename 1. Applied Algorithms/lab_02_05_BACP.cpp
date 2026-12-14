#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> credit(n);

    for (int i = 0; i < n; i++) {
        cin >> credit[i];
    }

    // pre[j] = tập các môn phải học trước môn j
    vector<int> pre(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;

            // A[i][j] = 1
            // => môn i phải học trước môn j
            if (x == 1) {
                pre[j] |= (1 << i);
            }
        }
    }

    int totalMask = 1 << n;
    int all = totalMask - 1;

    // ----------------------------------------------------
    // load[mask] = tổng số tín chỉ của các môn trong mask
    // ----------------------------------------------------

    vector<int> load(totalMask, 0);

    for (int mask = 1; mask < totalMask; mask++) {

        int bit = __builtin_ctz(mask);

        int prev = mask ^ (1 << bit);

        load[mask] = load[prev] + credit[bit];
    }

    // ----------------------------------------------------
    // available[mask]:
    // những môn chưa học và đã đủ điều kiện tiên quyết
    // ----------------------------------------------------

    vector<int> available(totalMask, 0);

    for (int mask = 0; mask < totalMask; mask++) {

        for (int i = 0; i < n; i++) {

            // đã học rồi
            if (mask & (1 << i))
                continue;

            // tất cả môn tiên quyết đã học
            if ((pre[i] & ~mask) == 0) {
                available[mask] |= (1 << i);
            }
        }
    }

    // ----------------------------------------------------
    // dp[k][mask]
    //
    // dùng k học kỳ đầu để học các môn trong mask
    // giá trị = tải lớn nhất nhỏ nhất có thể
    // ----------------------------------------------------

    vector<vector<int>> dp(
        m + 1,
        vector<int>(totalMask, INF)
    );

    dp[0][0] = 0;

    for (int k = 0; k < m; k++) {

        for (int mask = 0; mask < totalMask; mask++) {

            if (dp[k][mask] == INF)
                continue;

            // Có thể để kỳ này trống
            dp[k + 1][mask] =
                min(dp[k + 1][mask], dp[k][mask]);

            int canTake = available[mask];

            // sub = tập các môn học trong kỳ tiếp theo
            for (int sub = canTake;
                 sub > 0;
                 sub = (sub - 1) & canTake) {

                int newMask = mask | sub;

                int maxLoad =
                    max(dp[k][mask], load[sub]);

                dp[k + 1][newMask] =
                    min(dp[k + 1][newMask], maxLoad);
            }
        }
    }

    if (dp[m][all] == INF)
        cout << -1;
    else
        cout << dp[m][all];

    return 0;
}