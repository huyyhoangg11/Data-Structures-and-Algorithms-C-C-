#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, L1, L2;
    cin >> n >> L1 >> L2;

    vector<long long> dp(n + 1, 0);
    deque<int> dq;

    long long answer = 0;

    for (int i = 1; i <= n; ++i) {
        long long gold;
        cin >> gold;

        // Loai cac kho nam ngoai khoang cho phep.
        while (!dq.empty() && dq.front() < i - L2) {
            dq.pop_front();
        }

        // Them kho moi vao cua so.
        int j = i - L1;
        if (j >= 1) {
            while (!dq.empty() && dp[dq.back()] <= dp[j]) {
                dq.pop_back();
            }
            dq.push_back(j);
        }

        dp[i] = gold;
        if (!dq.empty()) {
            dp[i] += dp[dq.front()];
        }

        answer = max(answer, dp[i]);
    }

    cout << answer << '\n';
    return 0;
}
