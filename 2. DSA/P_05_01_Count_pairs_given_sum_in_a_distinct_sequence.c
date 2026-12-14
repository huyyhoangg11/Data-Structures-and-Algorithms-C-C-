#include <stdio.h>

long long int n, b;
long long int mark[1000005] = {0};
int q = 0;

int main() {
    scanf("%lld %lld", &n, &b);
    for (long long int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        if (b % 2 == 0 && a == b/2) continue;
        long long tmp = b - a;
        if (tmp >= 1) mark[tmp] = 1;
        if (mark[a] != 0) q++;
    }

    printf("%d\n", q);

    return 0;
}