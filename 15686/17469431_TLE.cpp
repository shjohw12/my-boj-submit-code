#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;
#define abs(a, b) ((a > b) ? (a - b) : (b - a))

bool T[51][51];
int H[100];
int C[13];
int comb[13];
int hnum=0, cnum=0;
int n, m;
unsigned res = -1;

void check(void)
{
    for (int i = 0; i < m; i++) {
        int idx = comb[i];
        T[(idx - 1) / n][(idx - 1) % n + 1] = true;
    }
    int ed = 0;
    for (int i = 0; i < hnum; i++) {
        int idx = H[i];
        int row = (idx - 1) / n;
        int col = (idx - 1) % n + 1;
        queue < pair <int, int> > q;
        bool visited[51][51];
        memset(visited, false, sizeof(visited));
        q.push(make_pair(row, col));
        int d;
        while (!q.empty()) {
            int nrow = q.front().first;
            int ncol = q.front().second;
            q.pop();
            if (visited[nrow][ncol]) continue;
            visited[nrow][ncol] = true;
            if (T[nrow][ncol]) {
                d = abs(row, nrow) + abs(col, ncol);
                break;
            }
            if (nrow != 1) q.push(make_pair(nrow-1, col));
            if (nrow != n) q.push(make_pair(nrow+1, col));
            if (ncol != 1) q.push(make_pair(nrow, ncol-1));
            if (ncol != n) q.push(make_pair(nrow, ncol+1));
        }
        ed += d;
    }
    if (ed < res) res = ed;
}

void combfun(int idx, int cnt)
{
    if (cnt == m) {
        check();
        memset(T, false, sizeof(T));
        return;
    }

    for (int i = idx; i <= cnum - m + cnt; i++) {
        comb[cnt] = C[i];
        combfun(i + 1, cnt + 1);
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int t;
            scanf(" %d", &t);
            if (t==1) H[hnum++] = i*n+j;
            else if (t==2) C[cnum++] = i*n+j;
        }
    }
    combfun(0, 0);
    printf("%d", res);
    return 0;
}