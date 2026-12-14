#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

void mergeSort(long long &count,int left, int right, vector<long long> &a, vector<long long> &temp) {
    if (right <= left) return;
    long long int mid = (left+right)/2;
    mergeSort(count, left, mid, a, temp);
    mergeSort(count, mid + 1, right, a, temp);

    long long int i = left, j = mid+1, k = left;
    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
            count += mid - i + 1;
        }
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];

    for (long long int i = left; i <= right; i++)
        a[i] = temp[i];
}

int main() {
    long long int n;
    cin>>n;

    vector<long long int> temp(n);

    vector<long long int> a(n);
    for(long long int i=0;i<n;i++) {
        cin>>a[i];
    }

    long long int count = 0;
    mergeSort(count, 0, n-1, a, temp);

    cout << count % 1000000007 << endl;
    return 0;
}