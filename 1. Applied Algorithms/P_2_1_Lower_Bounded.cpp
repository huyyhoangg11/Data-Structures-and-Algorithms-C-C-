#include <iostream>
using namespace std;

int main() {
    int n, D;
    cin >> n >> D;

    int a[1005];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int Q = 0;

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += a[j];
            if (sum >= D) {
                Q++;
            }
        }
    }

    cout << Q;

    return 0;
}
