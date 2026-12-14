#include <stdio.h>
#include <stdlib.h>
#define N 100000

int a[N];
int n;

void swap(int i, int j){
    int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
}

int partition(int L, int R, int indexPivot){
    int pivot = a[indexPivot];
    swap(indexPivot, R); // Đưa phần tử chốt (pivot) về cuối đoạn [L, R]
    int storeIndex = L;  // Vị trí lưu tiếp theo cho các phần tử nhỏ hơn pivot

    for (int i = L; i < R; i++) {
        if (a[i] < pivot) {
            swap(storeIndex, i);
            storeIndex++;
        }
    }
    swap(storeIndex, R); // Đưa pivot từ cuối mảng về đúng vị trí phân hoạch
    return storeIndex;   // Trả về chỉ số mới của pivot
}
void quickSort(int L, int R){
    if(L >= R) return;
    int index = rand()%(R-L)+L+1;
    index = partition(L, R, index);
    quickSort(L,index-1);
    quickSort(index+1,R);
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
    quickSort(0, n-1);
    print();
    return 0;
}
