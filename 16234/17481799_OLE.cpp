#include <stdio.h>
#include <memory.h>
using namespace std;
#define abs(a, b) ((a > b) ? (a - b) : (b - a))
#define canMerge(a, b) (((abs(a, b) >= l) && (abs(a, b) <= r)) ? (true) : (false))

struct point {
    int r;
    int c;
};

int A[52][52];
bool visited[51][51];
bool merged;
int curpop;
int curnum;
int n, l, r;
point M[2500];
int cnt = 0;

void dfs(int row, int col)
{
    if (visited[row][col]) return;
    visited[row][col] = true;
    int cur = A[row][col];
    curpop += cur;
    M[curnum].r = row;
    M[curnum++].c = col;
    if (col != n) {
        int next = A[row][col + 1];
        bool visit = visited[row][col + 1];
        if ((!visit) && (canMerge(cur, next))) {
            merged = true;
            dfs(row, col+1);
        }
    }
    if (row != n) {
        int next = A[row + 1][col];
        bool visit = visited[row + 1][col];
        if ((!visit) && (canMerge(cur, next))) {
            merged = true;
            dfs(row+1, col);
        }
    }
    if (col != 1) {
        int next = A[row][col - 1];
        bool visit = visited[row][col - 1];
        if ((!visit) && (canMerge(cur, next))) {
            merged = true;
            dfs(row, col-1);
        }
    }
    if (row != 1) {
        int next = A[row - 1][col];
        bool visit = visited[row - 1][col];
        if ((!visit) && (canMerge(cur, next))) {
            merged = true;
            dfs(row-1, col);
        }
    }
}

int main()
{
    scanf("%d %d %d", &n, &l, &r);
    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= n; j++) {
            scanf(" %d", p + j);
        }
    }

    do {
        merged = false;
        memset(visited, false, sizeof(visited));
        curnum = 0;
        curpop = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                for (int ii = 1; ii <= n; ii++) {
                    for (int jj = 1; jj <= n; jj++) {
                        printf("%d ", A[ii][jj]);
                    }
                    printf("\n");
                }
                printf("\n");
                memset(visited, false, sizeof(visited));
                dfs(i, j);
                int newpop = curpop / curnum;
                if (curnum > 1) {
                    for (int k = 0; k < curnum; k++) {
                        point p = M[k];
                        A[p.r][p.c] = newpop;
                        printf("%d %d\n", p.r, p.c);
                    }
                }
                curnum = 0;
                curpop = 0;
            }
        }
        cnt++;
    } while (merged);

    printf("%d", cnt);
}