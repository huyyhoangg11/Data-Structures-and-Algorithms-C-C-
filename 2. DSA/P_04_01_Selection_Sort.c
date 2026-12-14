#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define N 100000

int a[N];
int n;
void swap(int i, int j){
    int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
}

void selectionSort(){
    for(int i = 0; i <n-1;i++){
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[min_idx]) min_idx = j;
        }
        swap(i, min_idx);
    }
}
void print(){
    for(int i = 0; i < n;i++){
        printf("%d ",a[i]);
    }
}
void input(){
    scanf("%d",&n);
    for(int i = 0; i < n;i++) scanf("%d",&a[i]);
}

int main(){
    input();
    selectionSort();
    print();
    return 0;
}
