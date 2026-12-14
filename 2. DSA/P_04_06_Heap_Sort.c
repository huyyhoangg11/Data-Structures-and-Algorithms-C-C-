#include <stdio.h>
#include <stdlib.h>
#define N 100000

int a[N];
int n;
void swap(int i, int j){
    int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
}

void heapify(int i, int n){
    int L = 2 * i + 1;
    int R = 2 * i + 2;
    int max = i;

    if (L <= n && a[L] > a[max]) max = L;
    if (R <= n && a[R] > a[max]) max = R;
    if (max != i) {
        swap(i,max);
        heapify(max,n);
    }
}
void heapSort(){
    for(int i = (n-1)/2; i >= 0;i--) heapify(i,n-1);
    for(int i = n-1;i > 0;i--){
        swap(0,i);
        heapify(0,i-1);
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
    heapSort();
    print();
    return 0;
}
