#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Rect {
    int h, w;
};

int H, W, n;
vector<Rect> a;

bool mark[1005][1005] = {false};
int X[1005], Y[1005], O[1005];

void doMark(int vx, int vy, int vo, int k, bool value) {
    int wk = a[k].w;
    int hk = a[k].h;
    if (vo == 1) {
        wk = a[k].h;
        hk = a[k].w;
    }

    for (int i = vx; i <= vx + wk - 1; i++) {
        for (int j = vy; j <= vy + hk - 1; j++) {
            mark[i][j] = value;
        }
    }
}

bool check(int vx, int vy, int vo, int k) {
    int wk = a[k].w;
    int hk = a[k].h;
    if (vo == 1) {
        wk = a[k].h;
        hk = a[k].w;
    }

    for (int i = vx; i <= vx + wk - 1; i++) {
        for (int j = vy; j <= vy + hk - 1; j++) {
            if (mark[i][j]) return false;
        }
    }
    return true;
}

int Try(int k) {
    for (int vo = 0; vo <= 1; vo++) {
        int wk = a[k].w;
        int hk = a[k].h;
        if (vo == 1) {
            wk = a[k].h;
            hk = a[k].w;
        }

        for (int vx = 0; vx <= W - wk; vx++) {
            for (int vy = 0; vy <= H - hk; vy++) {
                if (check(vx, vy, vo, k)) {
                    X[k] = vx; Y[k] = vy; O[k] = vo;
                    doMark(vx, vy, vo, k, true);
                    if (k == n) return 1;
                    if (Try(k+1) == 1) return 1;
                    doMark(vx, vy, vo, k, false);
                }
            }
        }
    }
    return 0;
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    cin >> n;

    a.resize(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i].h >> a[i].w;
    }

    long long total_area = 0;
    for (int i = 1; i <= n; i++) {
        total_area += 1LL * a[i].h * a[i].w;
    }
    if (total_area > 1LL * H * W) {
        cout << 0;
        return 0;
    }

    sort(a.begin() + 1, a.end(), [](const Rect& u, const Rect& v) {
        return u.h * u.w > v.h * v.w;
    });

    cout << Try(1);

    return 0;
}