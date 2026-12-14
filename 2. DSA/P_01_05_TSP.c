#include <stdio.h>

#define MAX_N 20
#define INF 1000000000

int n;
int c[MAX_N][MAX_N];
int dp[1 << MAX_N][MAX_N];

int min(int a, int b) {
    return (a < b) ? a : b;
}

int main() {
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &c[i][j]);
        }
    }

    for (int mask = 0; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {
            dp[mask][i] = INF;
        }
    }

    dp[1][0] = 0;

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {

            if (dp[mask][i] == INF) {
                continue;
            }

            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {

                    int newMask = mask | (1 << j);

                    dp[newMask][j] = min(
                        dp[newMask][j],
                        dp[mask][i] + c[i][j]
                    );
                }
            }
        }
    }

    int fullMask = (1 << n) - 1;

    int answer = INF;

    for (int i = 1; i < n; i++) {
        answer = min(
            answer,
            dp[fullMask][i] + c[i][0]
        );
    }

    if (n == 1) {
        answer = 0;
    }

    printf("%d\n", answer);

    return 0;
}
