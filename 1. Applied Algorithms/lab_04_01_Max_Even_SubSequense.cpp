#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    const long long INF = LLONG_MAX;
    long long minPrefix[2] = {0, INF};
    long long prefix = 0;
    long long answer = LLONG_MIN;

    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        prefix += x;

        int parity = (prefix % 2 != 0);

        // Xet truoc khi cap nhat de doan con khong rong.
        if (minPrefix[parity] != INF) {
            answer = max(answer, prefix - minPrefix[parity]);
        }

        minPrefix[parity] = min(minPrefix[parity], prefix);
    }

    if (answer == LLONG_MIN) {
        cout << "NOT_FOUND\n";
    } else {
        cout << answer << '\n';
    }

    return 0;
}
