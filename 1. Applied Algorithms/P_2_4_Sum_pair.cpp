#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    long long int n, m;
    cin >> n >> m;
    long long int a[100005] = {0};
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int res = 0;

    sort(a, a + n);
    int i = 0;
    int j = n-1;
    while (i < j) {
        if (a[i] + a[j] == m) {
            res++;
            i++;
            j--;
        } else if (a[i] + a[j] < m) {
            i = i + 1;
        } else {
            j = j - 1;
        }
    }

    cout << res << endl;

    return 0;
}
