#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;
#define abs(a, b) ((a > b) ? (a - b) : (b - a))
struct qdata {
    int row;
    int col;
    int lev;
};
int r, c, age = 2;
int cnt = 0;
int n;
int A[20][20];
bool visited[20][20];
int res = 0;
int main()
{
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int t;
            scanf(" %d", &t);
            if (t == 0) continue;
            if (t == 9) {
                r = i;
                c = j;
                continue;
            }
            A[i][j] = t;
        }
    }

    while (1) {
        memset(visited, false, sizeof(visited));
        queue <qdata> q;
        qdata qd;
        qd.row = r;
        qd.col = c;
        qd.lev = 0;
        q.push(qd);
        bool found = false;
        int frow, fcol, flev;
        while (!q.empty()) {
            qd = q.front();
            q.pop();
            if (found) {
                if (qd.lev > flev) {
                    A[frow][fcol] = 0;
                    res += flev;
                    r = frow;
                    c = fcol;
                    if ((++cnt) == age) {
                        cnt = 0;
                        age++;
                    }
                    break;
                }
            }
            if ((qd.row == -1) || (qd.col == -1) || (qd.row == n) || (qd.col == n)) continue;
            if (visited[qd.row][qd.col]) continue;
            visited[qd.row][qd.col] = true;
            int status = A[qd.row][qd.col];
            if (status) {
                if (status < age) {
                    if (found) {
                        if (qd.row < frow) {
                            frow = qd.row;
                            fcol = qd.col;
                        }
                        else if (qd.row == frow) {
                            if (qd.col < fcol) {
                                frow = qd.row;
                                fcol = qd.col;
                            }
                        }
                    }
                    else {
                        found = true;
                        frow = qd.row;
                        fcol = qd.col;
                        flev = qd.lev;
                    }
                }
                else if (status > age) continue;
            }
            qd.lev++;
            qd.row--;
            q.push(qd);
            qd.row++;
            qd.col--;
            q.push(qd);
            qd.col += 2;
            q.push(qd);
            qd.row++;
            qd.col--;
            q.push(qd);
        }
        if (!found) break;
    }
    printf("%d", res);
    return 0;
}