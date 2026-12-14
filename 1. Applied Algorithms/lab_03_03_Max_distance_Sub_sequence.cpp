#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool check(long long d, const vector<long long> &a, int C) {
    int count = 1;
    long long last = a[0];

    for (int i = 1; i < a.size(); i++) {
        if (a[i] - last >= d) {
            last = a[i];
            count++;

            if (count >= C) return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, C;
        cin >> n >> C;

        vector<long long> a(n);

        for (int i = 0; i < n; i++) cin >> a[i];

        sort(a.begin(), a.end());

        long long left = 0;
        long long right = a[n - 1] - a[0];
        long long ans = 0;
        while (left <= right) {
            long long mid = left + (right - left) / 2;
            if (check(mid, a, C)) {
                ans = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        cout << ans << '\n';
    }
    return 0;
}