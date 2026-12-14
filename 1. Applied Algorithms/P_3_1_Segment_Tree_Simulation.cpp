#include <iostream>

using namespace std;
int a[100005];
int st[400020];

void build(int id, int l, int r) {
    if (l == r) {
        st[id] = a[l];
        return;
    }

    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}

void update(int id, int l, int r, int pos, int val) {
    if ( pos < l || pos > r) return;
    if (l == r) {
        st[id] = val;
        return;
    }

    int mid = (l + r) / 2;
    update(id * 2, l, mid, pos, val);
    update(id * 2 + 1, mid + 1, r, pos, val);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}

int get_max(int id, int l, int r, int u, int v) {
    if (r < u || l > v) return 0;
    if (u <= l && r <= v) return st[id];

    int mid = (l + r) / 2;
    return max(get_max(id * 2, l, mid, u, v), get_max(id * 2 + 1, mid + 1, r, u, v));
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    build(1, 1, n);

    int k;
    cin >> k;
    while (k--) {
        string cmd;
        cin >> cmd;
        if (cmd == "update") {
            int i, v;
            cin >> i >> v;
            update(1, 1, n, i, v);
        }

        if (cmd == "get-max") {
            int u, v;
            cin >> u >> v;
            cout << get_max(1, 1, n, u, v) << '\n';
        }
    }
    return 0;
}