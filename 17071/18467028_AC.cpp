#include <stdio.h>
#include <queue>
using namespace std;
#define MAX 500000

struct qdata {
    int myidx;
    int edidx;
    int sec;
};

bool A[MAX+1][2];
queue <qdata> q;
int main()
{
    int n, k;
    scanf("%d %d", &n, &k);
    qdata qd;
    qd.myidx = n;
    qd.edidx = k;
    qd.sec = 0;
    q.push(qd);
    while (!q.empty()) {
        qd = q.front();
        q.pop();
        if ((qd.myidx < 0) || (qd.myidx > MAX) || (qd.edidx > MAX)) continue;
        if (A[qd.edidx][qd.sec % 2]) {
            printf("%d", qd.sec);
            return 0;
        }
        if (A[qd.myidx][qd.sec % 2]) continue;
        A[qd.myidx][qd.sec % 2] = true;
        if (qd.myidx == qd.edidx) {
            printf("%d", qd.sec);
            return 0;
        }
        qd.sec++;
        qd.edidx += qd.sec;
        qd.myidx++;
        q.push(qd);
        qd.myidx -= 2;
        q.push(qd);
        qd.myidx = (qd.myidx + 1) * 2;
        q.push(qd);
    }
    printf("-1");
    return 0;
}