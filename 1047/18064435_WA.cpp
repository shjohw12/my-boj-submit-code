#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;

struct qdata {
    bool B[41];
    int cost, cur, lev;
};

int X[41];
int Y[41];
int C[41];
queue <qdata> q;

int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf(" %d %d %d", X+i, Y+i, C+i);
    qdata qd;
    memset(qd.B, false, sizeof(bool)*n);
    qd.cost = 0;
    qd.cur = -1;
    qd.lev = 0;
    q.push(qd);
    while (!q.empty()) {
        qd = q.front();
        q.pop();
        int xmin = 1000000, xmax = 1, ymin = 1000000, ymax = 1, costmax = 1;
        for (int i = 0; i < qd.cur; i++) {
            if (qd.B[i]) continue;
            int xcur = X[i], ycur = Y[i], costcur = C[i];
            if (xcur < xmin) xmin = xcur;
            if (xcur > xmax) xmax = xcur;
            if (ycur < ymin) ymin = ycur;
            if (ycur > ymax) ymax = ycur;
            if (costcur > costmax) costmax = costcur;
        }
        for (int i = qd.cur+1; i < n; i++) {
            int xcur = X[i], ycur = Y[i], costcur = C[i];
            if (xcur < xmin) xmin = xcur;
            if (xcur > xmax) xmax = xcur;
            if (ycur < ymin) ymin = ycur;
            if (ycur > ymax) ymax = ycur;
            if (costcur > costmax) costmax = costcur;
        }
        int xlen = xmax - xmin;
        int ylen = ymax - ymin;
        int rect;
        if (xlen == 0) rect = ylen;
        else if (ylen == 0) rect = xlen;
        else rect = (xlen + ylen) * 2;
        if (qd.cost >= rect) {
            printf("%d", qd.lev);
            break;
        }
        bool maxinedge = false;
        for (int i = 0; i < qd.cur; i++) {
            if (qd.B[i]) continue;
            int xcur = X[i], ycur = Y[i], costcur = C[i];
            if ( ( (xcur == xmin) || (xcur == xmax) ||
            (ycur == ymin) || (ycur == ymax) ) && (costcur == costmax) ) {
                maxinedge = true;
                break;
            }
        }
        if (!maxinedge) {
            for (int i = qd.cur+1; i < n; i++) {
                int xcur = X[i], ycur = Y[i], costcur = C[i];
                if ( ( (xcur == xmin) || (xcur == xmax) ||
                (ycur == ymin) || (ycur == ymax) ) && (costcur == costmax) ) {
                    maxinedge = true;
                    break;
                }
            }
        }
        qd.lev++;
        if (maxinedge) {
            for (int i = qd.cur+1; i < n; i++) {
                int xcur = X[i], ycur = Y[i], costcur = C[i];
                if ( (xcur == xmin) || (xcur == xmax) ||
                (ycur == ymin) || (ycur == ymax) )  {
                    qd.cur = i;
                    qd.B[i] = true;
                    qd.cost += C[i];
                    q.push(qd);
                    qd.cost -= C[i];
                    qd.B[i] = false;
                }
            }
        }
        else {
            for (int i = qd.cur+1; i < n; i++) {
                int xcur = X[i], ycur = Y[i], costcur = C[i];
                if ( (xcur == xmin) || (xcur == xmax) ||
                (ycur == ymin) || (ycur == ymax) || (costcur == costmax) ) {
                    qd.cur = i;
                    qd.B[i] = true;
                    qd.cost += C[i];
                    q.push(qd);
                    qd.cost -= C[i];
                    qd.B[i] = false;
                }
            }
        }
    }
    if (q.empty()) printf("%d", n);
    return 0;
}