using namespace std;

#include <stdio.h>
#include <queue>

struct q_value {
    int cur;
    int stg;
    int sec;
};

int A[1001];
queue <q_value> q;

int main()
{
    int s;
    scanf("%d", &s);

    q_value qv;
    qv.cur = 1;
    qv.stg = 0;
    qv.sec = 0;
    q.push(qv);
    A[0] = 1;
    A[1] = 1;

    while (!q.empty()) {
        qv = q.front();
        q.pop();
        int _cur = qv.cur;
        if (_cur == s) {
            printf("%d", qv.sec);
            break;
        }
        int _stg = qv.stg;
        int _sec = qv.sec;
        if (_cur >= 2) A[_cur] = _sec;

        qv.sec = _sec + 1;
        if (_cur) {
            qv.stg = _cur;
            q.push(qv);
        }
        int t = _cur + _stg;
        if ((!A[t]) && (t <= 1000)) {
            qv.cur = t;
            q.push(qv);
        }
        t = _cur - 1;
        if (!A[t]) {
            qv.cur = t;
            q.push(qv);
        }
    }

    return 0;
}