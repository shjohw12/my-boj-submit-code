#include <stdio.h>
#include <memory.h>
using namespace std;

int n, m, d;
bool A[16][16];
bool T[16][16];
int enemy;
bool visited[16];
int B[3];
int die[3][2];
int res = 0;

void game(void)
{
    int tenemy = enemy;
    int kill_num = 0;
    while (tenemy) {
        for (int i = 0; i < 3; i++) {
            int x = B[i];
            bool kill = false;
            for (int j = 1; j <= d; j++) {
                for (int k = 0; k < j; k++) {
                    if (x - j + 1 + k < 1) continue;
                    if (T[n - k][x - j + 1 + k]) {
                        kill = true;
                        die[i][0] = n - k;
                        die[i][1] = x - j + 1 + k;
                        break;
                    }
                }
                if (kill) break;
                for (int k = 1; k < j; k++) {
                    if (x + k > m) continue;
                    if (T[n - j + 1 + k][x + k]) {
                        kill = true;
                        die[i][0] = n - j + 1 + k;
                        die[i][1] = x + k;
                        break;
                    }
                }
                if (kill) break;
                die[i][0] = 0;
            }
        }

        for (int i = 0; i < 3; i++) {
            int *p = die[i];
            if (!p[0]) continue;
            if (T[p[0]][p[1]]) {
                T[p[0]][p[1]] = false;
                tenemy--;
                kill_num++;
            }
        }
        for (int i = 1; i <= m; i++) {
            if (T[n][i]) tenemy--;
        }

        for (int i = n; i > 1; i--) {
            memcpy(T[i], T[i - 1], sizeof(T[i - 1]));
        }
        memset(T[1], 0, sizeof(T[1]));
    }

    if (kill_num > res) res = kill_num;
}

void comb(int idx, int cnt)
{
    if (cnt == 3) {
        memcpy(T, A, sizeof(A));
        game();
        return;
    }
    if (visited[idx]) comb(idx + 1, cnt);

    for (int i = idx; i < m + cnt - 1; i++) {
        visited[i] = true;
        B[cnt] = i;
        comb(i + 1, cnt + 1);
        visited[i] = false;
    }
}

int main()
{
    scanf("%d %d %d", &n, &m, &d);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            getchar();
            int t;
            scanf("%d", &t);
            if (t) {
                A[i][j] = true;
                enemy++;
            }
        }
    }
    comb(1, 0);
    printf("%d", res);
    return 0;

}