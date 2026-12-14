#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define N 100000

int a[N];
int n;


void insertionSort(){
    for (int i=1; i < n; i++)  {
        int last = a[i];
        int j = i;
        while (j > 0 && a[j-1] > last) {
            a[j] = a[j-1];
            j--;
        }
        a[j] = last;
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
    insertionSort();
    print();
    return 0;
}
