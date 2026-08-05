#include <stdio.h>
#include <memory.h>
#include <queue>
using namespace std;

struct qdata {
    int prevStatus, curStatus, prevCost, curCost, rem;
};

int P[16][16];
unsigned A[65536];
queue <qdata> q;
int n, p;
unsigned res = -1;

int power_2(int k)
{
    if (k == 0) return 1;
    if (k == 1) return 2;
    int half = k / 2;
    return power_2(half) * power_2(k - half);
}

int main()
{
    scanf("%d ", &n);
    for (int i = 0; i < n; i++) {
        int *p = P[i];
        for (int j = 0; j < n; j++) scanf("%d ", p+j);
    }
    int initStatus = 0;
    int on = 0;
    for (int i = 0; i < n; i++) {
        char c;
        if ( (c = getchar()) == 'Y') {
            initStatus |= power_2(i);
            on++;
        }
    }
    scanf(" %d", &p);
    if (on >= p) {
        printf("0");
        return 0;
    }
    if (on == 0) {
        if (p != 0) {
            printf("-1");
            return 0;
        }
    }
    memset(A, -1, sizeof(unsigned)*65536);
    qdata qd;
    qd.curStatus = qd.prevStatus = initStatus;
    qd.curCost = qd.prevCost = 0;
    qd.rem = p - on;
    q.push(qd);
    while (!q.empty()) {
        qd = q.front();
        q.pop();
        if (qd.rem == 0) {
            if (qd.curCost < res) res = qd.curCost;
            continue;
        }
        if (A[qd.prevStatus] < qd.prevCost) continue;
        if (A[qd.curStatus] <= qd.curCost) continue;
        A[qd.curStatus] = qd.curCost;
        qd.rem -= 1;
        qd.prevStatus = qd.curStatus;
        qd.prevCost = qd.curCost;
        for (int i = 0; i < n; i++) {
            if (!(qd.curStatus & power_2(i))) {
                int min = 50;
                bool valid = false;
                for (int j = 0; j < n; j++) {
                    if (j == i) continue;
                    if (qd.curStatus & power_2(j)) {
                        valid = true;
                        if (P[j][i] < min) min = P[j][i];
                    }
                }
                if (valid) {
                    qd.curStatus |= power_2(i);
                    qd.curCost += min;
                    q.push(qd);
                    qd.curCost -= min;
                    qd.curStatus ^= power_2(i);
                }
            }
        }
    }
    printf("%d", res);
    return 0;
}