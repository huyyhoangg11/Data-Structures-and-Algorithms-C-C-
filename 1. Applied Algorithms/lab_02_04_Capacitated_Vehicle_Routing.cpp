#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K, Q;
    cin >> n >> K >> Q;

    vector<int> d(n);

    for (int i = 0; i < n; i++) {
        cin >> d[i];
    }

    // c[i][j]: khoảng cách từ i đến j
    // 0 là kho
    // khách hàng 1..n
    vector<vector<int>> c(n + 1, vector<int>(n + 1));

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            cin >> c[i][j];
        }
    }

    int totalMask = 1 << n;

    // ============================================================
    // 1. Tính tổng nhu cầu của mỗi tập khách hàng
    // ============================================================

    vector<int> demand(totalMask, 0);

    for (int mask = 1; mask < totalMask; mask++) {
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                demand[mask] += d[i];
            }
        }
    }

    // ============================================================
    // 2. TSP DP:
    //
    // tsp[mask][i] =
    // chi phí nhỏ nhất:
    // 0 -> ... các khách trong mask ... -> i
    //
    // i là khách hàng cuối cùng.
    // ============================================================

    vector<vector<long long>> tsp(
        totalMask,
        vector<long long>(n, INF)
    );

    // Từ kho đi thẳng tới khách hàng i
    for (int i = 0; i < n; i++) {
        tsp[1 << i][i] = c[0][i + 1];
    }

    for (int mask = 1; mask < totalMask; mask++) {

        for (int i = 0; i < n; i++) {

            // i phải thuộc mask
            if (!(mask & (1 << i)))
                continue;

            int prevMask = mask ^ (1 << i);

            // Nếu chỉ có một khách hàng
            if (prevMask == 0)
                continue;

            for (int j = 0; j < n; j++) {

                if (prevMask & (1 << j)) {

                    tsp[mask][i] =
                        min(
                            tsp[mask][i],
                            tsp[prevMask][j] + c[j + 1][i + 1]
                        );
                }
            }
        }
    }

    // ============================================================
    // routeCost[mask]:
    //
    // chi phí nhỏ nhất của một xe:
    //
    // 0 -> các khách hàng trong mask -> 0
    //
    // Chỉ hợp lệ nếu demand <= Q
    // ============================================================

    vector<long long> routeCost(totalMask, INF);

    // Xe không đi đâu
    routeCost[0] = 0;

    for (int mask = 1; mask < totalMask; mask++) {

        // Quá tải
        if (demand[mask] > Q)
            continue;

        for (int i = 0; i < n; i++) {

            if (mask & (1 << i)) {

                // i là khách hàng cuối cùng
                // sau đó quay về kho

                routeCost[mask] =
                    min(
                        routeCost[mask],
                        tsp[mask][i] + c[i + 1][0]
                    );
            }
        }
    }

    // ============================================================
    // 3. Chia khách hàng cho K xe
    //
    // dp[k][mask]:
    //
    // chi phí nhỏ nhất khi dùng k xe
    // để phục vụ tất cả khách hàng trong mask
    // ============================================================

    vector<vector<long long>> dp(
        K + 1,
        vector<long long>(totalMask, INF)
    );

    dp[0][0] = 0;

    for (int k = 1; k <= K; k++) {

        for (int mask = 0; mask < totalMask; mask++) {

            // Trường hợp xe thứ k không đi đâu
            dp[k][mask] = dp[k - 1][mask];

            // sub là tập khách hàng được giao cho xe thứ k
            for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {

                if (routeCost[sub] == INF)
                    continue;

                int remain = mask ^ sub;

                if (dp[k - 1][remain] == INF)
                    continue;

                dp[k][mask] =
                    min(
                        dp[k][mask],
                        dp[k - 1][remain] + routeCost[sub]
                    );
            }
        }
    }

    int allCustomers = totalMask - 1;

    if (dp[K][allCustomers] == INF)
        cout << -1;
    else
        cout << dp[K][allCustomers];

    return 0;
}