#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;

struct qdata {
    bool B[40];
    int cur;
    int cost;
    int lev;
};

int X[40];
int Y[40];
int C[40];
queue <qdata> q;

int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf(" %d %d %d", X+i, Y+i, C+i);
    qdata qd;
    memset(qd.B, false, sizeof(bool)*n);
    qd.lev = 1;
    for (int i = 0; i < n; i++) {
        qd.cur = i;
        qd.cost = C[i];
        qd.B[i] = true;
        q.push(qd);
        qd.B[i] = false;
    }
    while (1) {
        qd = q.front();
        q.pop();
        int cost = qd.cost;
        int cur = qd.cur;
        int xmin = 1000000, xmax = 1, ymin = 1000000, ymax = 1;
        for (int i = 0; i < n; i++) {
            if (qd.B[i]) continue;
            int xcur = X[i], ycur = Y[i];
            if (xcur < xmin) xmin = xcur;
            else if (xcur > xmax) xmax = xcur;
            if (ycur < ymin) ymin = ycur;
            else if (ycur > ymax) ymax = ycur;
        }
        int rect;
        if (xmax - xmin == 0) rect = ymax - ymin;
        else if (ymax - ymin == 0) rect = xmax - xmin;
        else rect = (ymax - ymin + xmax - xmin) * 2;
        if (cost >= rect) {
            printf("%d", qd.lev);
            break;
        }
        qd.lev += 1;
        for (int i = cur+1; i < n; i++) {
            qd.cur = i;
            qd.B[i] = true;
            qd.cost += C[i];
            q.push(qd);
            qd.cost -= C[i];
            qd.B[i] = false;
        }
    }
    return 0;
}