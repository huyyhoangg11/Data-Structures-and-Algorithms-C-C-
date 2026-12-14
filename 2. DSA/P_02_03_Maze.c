#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int R[4] = {-1, 1, 0, 0};
int L[4] = {0, 0, -1, 1};
int a[10000][10000];
int dista[10000][10000];

typedef struct Queue {
    int r, c;
    struct Queue* next;
}Queue;

Queue* first = NULL;
Queue* last = NULL;

Queue* makeQueue(int r, int c) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->r = r;
    q->c = c;
    q->next = NULL;
    return q;
}

int isEmpty() {
    return first == NULL;
}

void push(int r, int c) {
    Queue* q = makeQueue(r, c);

    if (isEmpty()) {
        first = q;
        last = q;
    }
    else {
        last->next = q;
        last = q;
    }
}

void pop(int* r, int* c) {
    if (isEmpty()) {
        return;
    }

    Queue* tmp = first;

    *r = tmp->r;
    *c = tmp->c;

    first = first->next;

    if (first == NULL) {
        last = NULL;
    }

    free(tmp);
}

int main() {
    int n, m, r, c;
    scanf("%d %d %d %d", &n, &m, &r, &c);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            scanf("%d", &a[i][j]);
            dista[i][j] = -1;
        }
    }

    push(r, c);
    dista[r][c] = 0;

    while (!isEmpty()) {
        int x, y;

        pop(&x, &y);

        for (int i = 0; i < 4; i++) {
            int dx = x + R[i];
            int dy = y + L[i];

            if (dx < 1 || dx > n || dy < 1 || dy > m) {
                printf("%d", dista[x][y] + 1);
                return 0;
            }

            if (dista[dx][dy] == -1 && a[dx][dy] == 0) {
                dista[dx][dy] = dista[x][y] + 1;
                push(dx, dy);
            }
        }
    }

    printf("-1");
    return 0;
}