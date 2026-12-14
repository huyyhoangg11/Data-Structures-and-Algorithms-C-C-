#include <stdio.h>
#include <string.h>

int n;
int t[20];
int mark[20] = {0};

void solution() {
    for (int i = 1; i <= n; i++) {
        printf("%d ", t[i]);
    }
    printf("\n");
}

int check(int v, int k) {
    return mark[v] != 1;
}
void try(int k){
    for (int v = 1; v <=n; v++) {
        if (check(v, k)) {
            t[k] = v;
            mark[v] = 1;
            if (k == n) solution();
            else try(k+1);
            mark[v] = 0;
        }
    }
}

int main() {
    scanf("%d", &n);
    try(1);
    return 0;
}
