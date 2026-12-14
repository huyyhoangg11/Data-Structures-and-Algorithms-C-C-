#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m;
vector<int> a;
vector<int> suffic_sum;
int solution = 0;

void Try(int step, int curr) {
    if (step == n - 1) {
        int remain = m - curr;
        if (remain > 0 && remain % a[n-1] == 0) solution++;
        return;
    }

    int max = ( m - curr - suffic_sum[step + 1] ) / a[step];
    for (int v = 1; v <= max; v++) {
        Try(step + 1, curr + a[step] * v);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;

    a.resize(n);
    suffic_sum.resize(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    suffic_sum[n-1] = a[n-1];
    for (int i = n - 2; i >= 0; i--) {
        suffic_sum[i] = suffic_sum[i+1] + a[i];
    }

    Try(0, 0);

    cout << solution << endl;
    return 0;
}