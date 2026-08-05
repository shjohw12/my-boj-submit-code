#include <stdio.h>
#include <memory.h>
#include <vector>
#include <queue>
using namespace std;

typedef bool ladder[32][11];
struct qdata {
    ladder _ladder;
    int level;
    int row;
    int col;
};
queue <qdata> q;
bool G[300][300];
int main()
{
    int n, m, h;
    scanf("%d %d %d", &n, &m, &h);
    qdata init;
    init.level = 0;
    memset(init._ladder, false, sizeof(ladder));
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        init._ladder[a][b] = true;
    }
    init.row = 0;
    init.col = 0;
    q.push(init);
    while (!q.empty()) {
        qdata cur = q.front();
        if (cur.level > 3) break;
        ladder T;
        memcpy(T, cur._ladder, sizeof(ladder));
        q.pop();

        ladder next;
        memset(next, false, sizeof(ladder));
        vector < pair <int, int> > v;
        bool match = true;
        for (int i = 1; i <= n; i++) { // i = col
            int col = i;
            v.clear();
            for (int j = 1; j <= h; j++) { // j = row
                if (T[j][col]) col++;
                else if (T[j][col-1]) col--;
                else {
                    if ((col > 1) && (!T[j][col-2])) v.push_back(make_pair(j, col-1));
                    if ((col < n) && (!T[j][col+1])) v.push_back(make_pair(j, col));
                }
            }
            if (col != i) {
                match = false;
                vector < pair <int, int> >::iterator iter;
                for (iter = v.begin(); iter != v.end(); iter++) {
                    pair <int, int> p = *iter;
                    next[p.first][p.second] = true;
                }
            }
        }
        if (match) {
            printf("%d", cur.level);
            return 0;
        }
        cur.level++;
        int grow = init.row * h + init.col;
        for (int i = 1; i <= h; i++) {
            for (int j = 1; j <= n-1; j++) {
                int gcol = i * h + j;
                if ((next[i][j]) && (!G[grow][gcol])) {
                    G[gcol][grow] = true;
                    T[i][j] = true;
                    memcpy(cur._ladder, T, sizeof(ladder));
                    cur.row = i;
                    cur.col = j;
                    q.push(cur);
                    T[i][j] = false;
                }
            }
        }
    }
    printf("-1");
    return 0;
}