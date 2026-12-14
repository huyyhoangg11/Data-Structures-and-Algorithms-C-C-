#include <iostream>
#include <queue>

using namespace std;

int a[1000][1000];
int dista[1000][1000];

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

struct Cell {
    int r, c;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, r, c;
    cin >> n >> m >> r >> c;

    r--;
    c--;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
            dista[i][j] = -1;
        }
    }

    queue<Cell> q;
    q.push({r, c});
    dista[r][c] = 0;

    while (!q.empty()) {
        Cell curr = q.front();
        q.pop();

        int x = curr.c;
        int y = curr.r;

        for (int i = 0; i < 4; i++) {
            int nx = x + dc[i];
            int ny = y + dr[i];

            if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                cout << dista[y][x] + 1;
                return 0;
            }

            if (dista[ny][nx] == -1 && a[ny][nx] == 0) {
                dista[ny][nx] = dista[y][x] + 1;
                q.push({ny, nx});
            }
        }
    }

    cout << -1 << endl;
    return 0;

}