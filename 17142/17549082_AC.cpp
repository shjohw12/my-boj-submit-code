#include <stdio.h>
#include <memory.h>
#include <vector>
#include <queue>
using namespace std;
struct qdata {
    int first;
    int second;
    int level;
};
int n, m;
int valid[52][52];
int tmp[52][52];
int virus[10];
vector < pair <int, int> > v;
int safe = 0;
unsigned res = -1;

void comb(int idx, int cnt)
{
    if (cnt == m) {
        memcpy(tmp, valid, sizeof(int) * 52 * 52);
        queue < qdata > q;
        for (int i = 0; i < m; i++) {
            pair <int, int> p = v[virus[i]];
            qdata qd;
            qd.first = p.first;
            qd.second = p.second;
            qd.level = 0;
            q.push(qd);
        }
        int tsafe = safe;
        while (!q.empty()) {
            qdata qd = q.front();
            q.pop();
            int status = tmp[qd.first][qd.second];
            if (status == 0) continue;
            if (status == 1) {
                tsafe--;
                if (tsafe == 0) {
                    if (qd.level < res) res = qd.level;
                    break;
                }
            }
            tmp[qd.first][qd.second] = 0;

            qd.level++;
            qd.first--;
            q.push(qd);
            qd.first++;
            qd.second--;
            q.push(qd);
            qd.second += 2;
            q.push(qd);
            qd.second--;
            qd.first++;
            q.push(qd);
        }
        return;
    }

    int lim = v.size() - m + cnt;
    for (int i = idx; i <= lim; i++) {
        virus[cnt] = i;
        comb(i + 1, cnt + 1);
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int t;
            scanf(" %d", &t);
            if (t == 0) {
                valid[i][j] = 1;
                safe++;
            }
            else if (t == 2) {
                valid[i][j] = 2;
                v.push_back(make_pair(i, j));
            }
        }
    }
    if (safe == 0) {
        printf("0");
        return 0;
    }
    comb(0, 0);
    printf("%d", res);
    return 0;
}