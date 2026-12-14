#include <stdio.h>
#include <string.h>

void move(int n, int a, int b, int c) {
    if (n == 1) {
        printf("%d %d\n", a, b);
        return;
    }

    move(n - 1, a, c, b);

    printf("%d %d\n", a, b);

    move(n - 1, c, b, a);
}

int main() {
    int n, a, b, c;
    scanf("%d %d %d %d", &n, &a, &b, &c);
    int count = (1 << n) - 1;
    printf("%d\n", count);
    move(n, a, b, c);
    return 0;
}
