#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

long long maxHistogramArea(const vector<int>& h) {
    int m = h.size();
    vector<int> L(m), R(m);
    stack<int> st;

    for (int j = 0; j < m; ++j) {
        while (!st.empty() && h[j] < h[st.top()]) {
            R[st.top()] = j;
            st.pop();
        }

        st.push(j);
    }

    while (!st.empty()) {
        R[st.top()] = m;
        st.pop();
    }

    for (int j = m - 1; j >= 0; --j) {
        while (!st.empty() && h[j] < h[st.top()]) {
            L[st.top()] = j;
            st.pop();
        }

        st.push(j);
    }

    while (!st.empty()) {
        L[st.top()] = -1;
        st.pop();
    }

    long long max_area = 0;
    for (int j = 0; j < m; ++j) {
        long long area = 1LL * h[j] * (R[j] - L[j] - 1);
        max_area = max(max_area, area);
    }

    return max_area;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> h(m, 0);
    long long max_rect = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int val;
            cin >> val;

            if (val == 1) {
                h[j] += 1;
            } else {
                h[j] = 0;
            }
        }

        max_rect = max(max_rect, maxHistogramArea(h));
    }

    cout << max_rect << "\n";

    return 0;
}