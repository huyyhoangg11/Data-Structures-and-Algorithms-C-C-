#include <iostream>

using namespace std;

int main() {
    int n;
    int t[100005];

    cin>>n;

    long long prefix[100005] = {0};

    for(int i=1;i<=n;i++) {
        cin>>t[i];
        if (i == 1) prefix[i] = t[i];
        else prefix[i] = prefix[i-1] + t[i];
    }

    int q;
    cin>>q;

    for(int i=1;i<=q;i++) {
        int a, b;
        cin>>a>>b;
        long long int s = prefix[b] - prefix[a-1];
        cout<<s<<endl;
    }
    return 0;
}
