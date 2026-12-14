#include <stdio.h>
#include <string.h>

int n;
int t[20];

void solution() {
    for (int i = 1; i <= n; i++) {
        printf("%d", t[i]);
    }
    printf("\n");
}

int check(int v, int k) {
    if (k == 1 || v == 0) return 1;

    return t[k-1] == v ? 0 : 1;
}
void try(int k){
    for (int v = 0; v <=1; v++) {
        if (check(v, k)) {
            t[k] = v;
            if (k == n) solution();
            else try(k+1);
        }
    }
}

int main() {
    scanf("%d", &n);
    try(1);
    return 0;
}
