#include <stdio.h>
#include <memory.h>
#include <vector>
using namespace std;
bool valid[10][10];
bool tmp[10][10];
vector < pair <int, int> > v;
int n, m;
int res = 0;

void expns(int row, int col)
{
    if (!tmp[row][col]) return;
    tmp[row][col] = false;
    expns(row + 1, col);
    expns(row - 1, col);
    expns(row, col + 1);
    expns(row, col - 1);
}

void comb(int idx, int cnt)
{
    if (cnt == 3) {
        vector < pair <int, int> > :: iterator iter;
        memcpy(tmp, valid, sizeof(bool) * 100);
        for (iter = v.begin(); iter != v.end(); iter++) {
            pair <int, int> p = *iter;
            tmp[p.first][p.second] = true;
            expns(p.first, p.second);
        }
        int safe = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (tmp[i][j]) safe++;
            }
        }
        if (safe > res) res = safe;
        return;
    }

    for (int i = idx; i <= n*m - 2 + cnt; i++) {
        int row = (i - 1) / m + 1;
        int col = (i - 1) % m + 1;
        if (!valid[row][col]) continue;
        valid[row][col] = false;
        comb(i + 1, cnt + 1);
        valid[row][col] = true;
    }
}

int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int t;
            scanf(" %d", &t);
            if (t == 0) valid[i][j] = true;
            else if (t == 2) v.push_back(make_pair(i, j));
        }
    }
    comb(1, 0);
    printf("%d", res);
    return 0;
}