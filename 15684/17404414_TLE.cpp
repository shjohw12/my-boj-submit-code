#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <vector>
using namespace std;

typedef bool ladder[32][11];
unsigned res = -1;
ladder A;
bool G[400][400];
int n, m, h;

void DFS(int r, int c, int lev)
{
    if (lev > 3) return;

    ladder next;
    memset(next, false, sizeof(ladder));
    vector < pair <int, int> > v;
    bool match = true;
    for (int i = 1; i <= n; i++) { // i = col
        int col = i;
        v.clear();
        for (int j = 1; j <= h; j++) { // j = row
            if (A[j][col]) col++;
            else if (A[j][col-1]) col--;
            else {
                if ((col > 1) && (!A[j][col-2])) v.push_back(make_pair(j, col-1));
                if ((col < n) && (!A[j][col+1])) v.push_back(make_pair(j, col));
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
        if (lev == 1) {
            printf("1");
            exit(0);
        }
        if (lev < res) res = lev;
        return;
    }
    int grow = c * h + r;
    for (int i = 1; i <= h; i++) {
        for (int j = 1; j <= n-1; j++) {
            int gcol = j * h + i;
            if ((next[i][j]) && (!G[grow][gcol])) {
                G[gcol][grow] = true;
                A[i][j] = true;
                DFS(i, j, lev+1);
                A[i][j] = false;
            }
        }
    }
}

int main()
{
    scanf("%d %d %d", &n, &m, &h);
    if (m == 0) {
        printf("0");
        return 0;
    }
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        A[a][b] = true;
    }
    DFS(0, 0, 0);
    printf("%d", res);
    return 0;
}