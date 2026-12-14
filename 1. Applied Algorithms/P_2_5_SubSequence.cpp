#include <iostream>

using namespace std;

int main() {
    int n, q;
    cin>>n>>q;

    int t[1000005];

    for(int i=0;i<n;i++) {
        cin>>t[i];
    }

    long long sum = 0;
    int left = 0;
    int ans = -1;

    for (int right = 0; right < n; right++) {
        sum += t[right];

        while (sum > q && left <= right) {
            sum -= t[left];
            left++;
        }

        if (sum <= q) {
            ans = max(ans, right - left + 1);
        }
    }

    cout<<ans<<endl;

    return 0;
}
