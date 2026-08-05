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
bool valid[52][52];
bool tmp[52][52];
int virus[10];
vector < pair <int, int> > v;
queue < qdata > q;
unsigned res = -1;

void comb(int idx, int cnt)
{
    if (cnt == m) {
        memcpy(tmp, valid, sizeof(bool) * 52 * 52);
        for (int i = 0; i < m; i++) {
            pair <int, int> p = v[virus[i]];
            tmp[p.first][p.second] = true;
            qdata qd;
            qd.first = p.first;
            qd.second = p.second;
            qd.level = 0;
            q.push(qd);
        }
        int sec;
        while (!q.empty()) {
            qdata qd = q.front();
            q.pop();
            if (!tmp[qd.first][qd.second]) continue;
            tmp[qd.first][qd.second] = false;
            sec = qd.level;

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
        bool sc = true;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (tmp[i][j]) {
                    sc = false;
                    break;
                }
            }
            if (!sc) break;
        }
        if (sc) {
            if (sec < res) res = sec;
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
            if (t == 0) valid[i][j] = true;
            else if (t == 2) v.push_back(make_pair(i, j));
        }
    }
    comb(0, 0);
    printf("%d", res);
}