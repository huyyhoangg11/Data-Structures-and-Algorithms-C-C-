#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Segment {
    int a;
    int b;
};

int main() {
    int n;
    cin >> n;

    vector<Segment> s(n);

    for (int i = 0; i < n; i++) {
        cin >> s[i].a >> s[i].b;
    }

    sort(s.begin(), s.end(), [] (const Segment& a, const Segment& b) {
        return a.b < b.b;
    });

    int count = 0;
    int last = -1;

    for (int i = 0; i < n; i++) {
        if (s[i].a > last) {
            last = s[i].b;
            count++;
        }
    }

    cout << count << endl;
    return 0;
}