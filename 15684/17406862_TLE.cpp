#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <vector>
using namespace std;

struct vdata {
    int row;
    int col;
};

typedef bool ladder[32][11];
unsigned res = -1;
ladder A;
int n, m, h;

void DFS(int c, int lev)
{
    if (lev > 3) return;

    ladder next;
    memset(next, false, sizeof(ladder));
    vector <vdata> v;
    bool match = true;
    for (int i = 1; i <= n; i++) { // i = col
        int col = i;
        for (int j = 1; j <= h; j++) { // j = row
            if (A[j][col]) col++;
            else if (A[j][col-1]) col--;
            else {
                if ((col > 1) && (!A[j][col-2])) {
                    vdata vd;
                    vd.row = j;
                    vd.col = col-1;
                    v.push_back(vd);
                }
                if ((col < n) && (!A[j][col+1])) {
                    vdata vd;
                    vd.row = j;
                    vd.col = col;
                    v.push_back(vd);
                }
            }
        }
        if (col != i) {
            match = false;
            vector <vdata>::iterator iter;
            for (iter = v.begin(); iter != v.end(); iter++) {
                vdata vd = *iter;
                if (!next[vd.row][vd.col]) {
                    next[vd.row][vd.col] = true;
                    A[vd.row][vd.col] = true;
                    DFS(vd.col, lev+1);
                    A[vd.row][vd.col] = false;
                }
            }
            v.clear();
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
    DFS(1, 0);
    printf("%d", res);
    return 0;
}