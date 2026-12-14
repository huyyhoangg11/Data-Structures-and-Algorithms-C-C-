#include <bits/stdc++.h>

using namespace std;

bool check(int d, vector<int> &a, int C) {
    int count = 1;
    int last = a[0];

    for (int i = 1; i < a.size(); i++) {
        if (a[i] - last >= d) {
            last = a[i];
            count++;
        }
        if (count == C) return true;
    }

    return false;
}

int main() {
    int T;
    cin >> T;

    while(T--) {
        int n, c;
        cin >> n >> c;
        vector<int> a(n);
        for(int i=0;i<n;i++) {
            cin >> a[i];
        }

        sort(a.begin(), a.end());

        int left = 0;
        int right = a[n-1] - a[0];
        int ans = 0;

        while (left <= right) {
            int mid = left + (right - left)/2;

            if (check(mid, a, c)) {
                ans = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        cout << ans << endl;

    }
    return 0;
}