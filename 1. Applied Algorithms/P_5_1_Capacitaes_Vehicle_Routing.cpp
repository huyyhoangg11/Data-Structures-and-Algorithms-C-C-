#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

const int MAX_N = 25;
const int MAX_K = 15;
const int INF = 1e9;

int n, K, Q;
int d[MAX_N];
int c[MAX_N][MAX_N];
int Cmin = INF;

int x[MAX_N];
int y[MAX_K];
int load[MAX_K];
bool visited[MAX_N];

int f = 0;
int f_best = INF;
int segments = 0;
int nbR = 0;

void updateBest() {
    if (f < f_best) {
        f_best = f;
    }
}

bool checkX(int v, int k) {
    if (v > 0 && visited[v] == true) return false;
    if (load[k] + d[v] > Q) return false;
    return true;
}

bool checkY(int v, int k) {
    if (v == 0) return true;
    if (load[k] + d[v] > Q) return false;
    if (visited[v] == true) return false;
    return true;
}

void TRY_X(int s, int k) {
    if (s == 0) {                       // Trường hợp đặc biệt: xe k không hoạt động
        if (k < K) TRY_X(y[k + 1], k + 1);
        return;
    }

    for (int v = 0; v <= n; v++) {
        if (checkX(v, k)) {
            x[s] = v;
            visited[v] = true;
            f += c[s][v];
            load[k] += d[v];
            segments++;

            if (v > 0) {                // Nhánh A: Xe k đi tiếp tới khách hàng v
                if (f + (n + nbR - segments) * Cmin < f_best)
                    TRY_X(v, k);
            } else {                    // Nhánh B (v == 0): Xe k kết thúc chuyến, về kho 0
                if (k == K) {
                    if (segments == n + nbR) updateBest();
                } else {
                    if (f + (n + nbR - segments) * Cmin < f_best)
                        TRY_X(y[k + 1], k + 1);
                }
            }

            visited[v] = false;         // Hoàn trả trạng thái (Quay lui)
            f -= c[s][v];
            load[k] -= d[v];
            segments--;
        }
    }
}

void TRY_Y(int k) {
    int s = 0;
    if (y[k - 1] > 0) s = y[k - 1] + 1; // Bước 1: Phá đối xứng

    for (int v = s; v <= n; v++) {
        if (checkY(v, k)) {
            y[k] = v;
            if (v > 0) {                // Bước 2: Nếu xe k có xuất phát
                segments++;
                visited[v] = true;
                f += c[0][v];
                load[k] += d[v];
            }

            if (k < K) TRY_Y(k + 1);    // Bước 3: Chưa đủ K xe -> chọn tiếp cho xe k+1
            else {                      // Đã chọn xong cho cả K xe -> sang Pha 2
                nbR = segments;
                if (nbR > 0) TRY_X(y[1], 1);
            }

            if (v > 0) {                // Bước 4: Hoàn trả trạng thái (Quay lui)
                load[k] -= d[v];
                visited[v] = false;
                f -= c[0][v];
                segments--;
            }
        }
    }
}


void solve() {
    f = 0;
    f_best = INF;
    segments = 0;
    y[0] = 0;
    d[0] = 0;

    for (int v = 0; v <= n; v++) visited[v] = false;
    for (int k = 1; k <= K; k++) load[k] = 0;

    TRY_Y(1);
    cout << f_best << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> K >> Q;
    for (int i = 1; i <= n; i++) cin >> d[i];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            cin >> c[i][j];
            if (i != j && c[i][j] < Cmin) {
                Cmin = c[i][j];
            }
        }
    }

    solve();
    return 0;
}