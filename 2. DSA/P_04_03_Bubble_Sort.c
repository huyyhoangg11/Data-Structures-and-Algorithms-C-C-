#include <stdio.h>
#include <stdlib.h>
#define N 100000

int a[N];
int n;
void swap(int i, int j){
    int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
}

void bubbleSort() {
    int i, j;
    for (i = n - 1; i > 0; i--) {
        int swapped = 0;
        for (j = 1; j <= i; j++) {
            if (a[j - 1] > a[j]) {
                swap(j - 1, j);
                swapped = 1;
            }
        }
        if (swapped == 0) break;
    }
}

void print(){
    for(int i = 0; i < n;i++){
        printf("%d ",a[i]);
    }
}
void input(){
    scanf("%d",&n);
    for(int i = 0; i < n;i++) {
        scanf("%d",&a[i]);
    }
}

int main(){
    input();
    bubbleSort();
    print();
    return 0;
}
