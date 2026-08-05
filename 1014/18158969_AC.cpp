#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;

struct room {
    int B[10][10];
    int idx;
    int prevStatus; // row status (bitmask)
    int num; // student num
    bool mine;
};

struct cmp {
    bool operator() (room u, room v) {
        return u.idx > v.idx;
    }
};

int A[10][1024];
priority_queue < room, vector <room>, cmp > q;
int n, m;

int power_2(int k)
{
    if (k == 0) return 1;
    if (k == 1) return 2;
    int half = k / 2;
    return power_2(half) * power_2(k - half);
}

int main()
{
    int TC;
    scanf("%d", &TC);
    for (int t = 0; t < TC; t++) {
        memset(A, 0, sizeof(int)*10240);
        room r;
        memset(r.B, 0, sizeof(int)*100);
        r.idx = 0;
        r.num = 0;
        r.mine = false;
        scanf(" %d %d", &n, &m);
        for (int i = 0; i < n; i++) {
            getchar();
            for (int j = 0; j < m; j++) {
                if (getchar() == 'x') r.B[i][j] = 1;
            }
        }
        q.push(r);
        int res = 0;
        while (!q.empty()) {
            room r = q.top();
            q.pop();
            int row = r.idx / m;
            int col = r.idx % m;
            if ((col == 0) && (row > 0)) {
                r.mine = false;
                int status = 0;
                int num = 0;
                for (int i = 0; i < m; i++) {
                    if (r.B[row-1][i] == 2) {
                        status |= power_2(i);
                        num++;
                    }
                }
                r.prevStatus = status;
                r.num += num;
                if (row == n) {
                    int fs = 0;
                    if (res < r.num) res = r.num;
                    continue;
                }
            }
            if (row > 0) {
                int prevNum = A[row-1][r.prevStatus];
                if (prevNum) {
                    if (r.num < prevNum) continue;
                    else if (r.num > prevNum) {
                        A[row-1][r.prevStatus] = r.num;
                        r.mine = true;
                    }
                    else {
                        if (!r.mine) continue;
                    }
                }
                else {
                    A[row-1][r.prevStatus] = r.num;
                    r.mine = true;
                }
            }
            r.idx++;
            q.push(r);
            if (r.B[row][col] == 0) {
                r.B[row][col] = 2;
                if (col < m-1) {
                    r.B[row][col+1] = 1;
                }
                if (row < n-1) {
                    if (col > 0) r.B[row+1][col-1] = 1;
                    if (col < m-1) r.B[row+1][col+1] = 1;
                }
                q.push(r);
            }
        }
        printf("%d\n", res);
    }
    return 0;
}