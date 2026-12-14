#include <stdio.h>
#include <stdlib.h>

int n;
int fixedRow, fixedCol;

int x[20];          // x[col] = row
int usedRow[20];    // hàng đã dùng
int diag1[40];      // row - col + n
int diag2[40];      // row + col

void printSolution() {
    for (int col = 1; col <= n; col++) {
        printf("%d", x[col]);

        if (col < n)
            printf(" ");
    }

    printf("\n");
}

void backtrack(int col) {
    if (col > n) {
        printSolution();
        return;
    }

    // Nếu đây là cột có quân hậu cố định
    if (col == fixedCol) {
        int row = fixedRow;

        if (!usedRow[row] &&
            !diag1[row - col + n] &&
            !diag2[row + col]) {

            x[col] = row;

            usedRow[row] = 1;
            diag1[row - col + n] = 1;
            diag2[row + col] = 1;

            backtrack(col + 1);

            usedRow[row] = 0;
            diag1[row - col + n] = 0;
            diag2[row + col] = 0;
            }

        return;
    }

    // Thử từng hàng
    for (int row = 1; row <= n; row++) {

        if (!usedRow[row] &&
            !diag1[row - col + n] &&
            !diag2[row + col]) {

            x[col] = row;

            usedRow[row] = 1;
            diag1[row - col + n] = 1;
            diag2[row + col] = 1;

            backtrack(col + 1);

            usedRow[row] = 0;
            diag1[row - col + n] = 0;
            diag2[row + col] = 0;
            }
    }
}

int main() {
    scanf("%d %d %d", &n, &fixedRow, &fixedCol);

    backtrack(1);

    return 0;
}
