#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int a;
    int b;
} Segment;

int cmp(const void *x, const void *y) {
    Segment *p = (Segment *)x;
    Segment *q = (Segment *)y;

    return p->b - q->b;
}

int main() {
    int n;
    scanf("%d", &n);

    Segment seg[100005];

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &seg[i].a, &seg[i].b);
    }

    qsort(seg, n, sizeof(Segment), cmp);

    int count = 0;
    int last = -1;

    for (int i = 0; i < n; i++) {
        if (seg[i].a > last) {
            count++;
            last = seg[i].b;
        }
        if (seg[i].a == last && seg[i].b < last) {
            last = seg[i].b;
        }
    }

    printf("%d\n", count);

    return 0;
}