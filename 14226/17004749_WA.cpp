using namespace std;

#include <stdio.h>
#include <queue>

struct q_value {
    int cur;
    int stg;
    int sec;
};

bool A[2000];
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
    A[0] = true;
    A[1] = true;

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
        A[_cur] = true;

        qv.sec = _sec + 1;
        if (_cur != _stg) {
            qv.stg = _cur;
            q.push(qv);
        }
        int t = _cur + _stg;
        if (t < 2000) {
            qv.cur = t;
            q.push(qv);
        }
        t = _cur - 1;
        if (t >= 0) {
            qv.cur = t;
            q.push(qv);
        }
    }

    return 0;
}