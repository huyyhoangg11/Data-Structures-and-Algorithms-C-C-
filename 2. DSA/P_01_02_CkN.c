#include <stdio.h>
#include <string.h>

#define MOD 1000000007LL

long long int mark[1000][1000] = {0};

long long int try(int k, int n){
    if ( k == n || k == 0) return 1;
    else {
        if (mark[k][n] == 0) {
            mark[k][n] = (try(k, n - 1) + try(k - 1, n - 1)) % MOD;
        }
    }
    return mark[k][n];
}

int main() {
    int k, n;

    scanf("%d %d", &k, &n);

    long long int sum = try(k, n);
    printf("%lld", sum);
    return 0;
}
