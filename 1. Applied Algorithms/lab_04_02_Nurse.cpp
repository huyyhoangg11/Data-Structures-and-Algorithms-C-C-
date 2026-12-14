#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K1, K2;
    cin >> N >> K1 >> K2;

    const long long MOD = 1000000007;

    vector<long long> work(N + 1, 0);
    vector<long long> rest(N + 1, 0);

    // Trang thai gia de dot lam viec co the bat dau ngay 1.
    rest[0] = 1;

    for (int i = 1; i <= N; ++i) {
        // Cho phep ngay dau tien la ngay nghi.
        rest[i] = (i == 1) ? 1 : work[i - 1];

        for (int len = K1; len <= K2 && len <= i; ++len) {
            work[i] = (work[i] + rest[i - len]) % MOD;
        }
    }

    long long answer = (work[N] + rest[N]) % MOD;

    // Bo dong nay neu de cho phep lam viec ca N ngay.
    if (K1 <= N && N <= K2) answer = (answer - 1 + MOD) % MOD;

    cout << answer << '\n';

    return 0;
}
