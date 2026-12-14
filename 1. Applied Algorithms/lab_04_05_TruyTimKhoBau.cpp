#include <bits/stdc++.h>
using namespace std;

struct Treasure {
    long long x, y, gold;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Treasure> a(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i].x >> a[i].y >> a[i].gold;
    }

    sort(a.begin(), a.end(),
         [](const Treasure& u, const Treasure& v) {
             if (u.x != v.x) return u.x < v.x;
             return u.y < v.y;
         });

    vector<long long> dp(n);
    long long answer = 0;

    for (int i = 0; i < n; ++i) {
        // Tu (0, 0) co the den bat ky kho nao.
        dp[i] = a[i].gold;

        for (int j = 0; j < i; ++j) {
            if (a[j].y <= a[i].y) {
                dp[i] = max(dp[i], dp[j] + a[i].gold);
            }
        }

        answer = max(answer, dp[i]);
    }

    cout << answer << '\n';
    return 0;
}
