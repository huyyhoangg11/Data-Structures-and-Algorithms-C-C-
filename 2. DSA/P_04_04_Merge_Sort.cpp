#include <stdio.h>
#include <stdlib.h>
#define N 100000

int a[N];
int ta[N];
int n;


void merge(int L, int M, int R){
    int i = L, j = M + 1, k = L;

    while (i <= M && j <= R) {
        if (a[i] < a[j]) {
            ta[k++] = a[i++];
        } else {
            ta[k++] = a[j++];
        }
    }

    while (i <= M) {
        ta[k++] = a[i++];
    }
    while (j <= R) {
        ta[k++] = a[j++];
    }
    for (int p = L; p <= R; p++) {
        a[p] = ta[p];
    }
}
void mergeSort(int L, int R){
    if(L >= R)return;
    int M= (L+R)/2;
    mergeSort(L,M);
    mergeSort(M+1,R);
    merge(L,M,R);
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
    mergeSort(0,n-1);
    print();
    return 0;
}
