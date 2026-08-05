using namespace std;

#include <stdio.h>
#include <queue>

struct q_value {
    int cur;
    int stg;
    int sec;
};

bool A[1050][1050]; // [cur][stg]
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

    while (!q.empty()) {
        qv = q.front();
        q.pop();
        int _cur = qv.cur;
        if (_cur == s) {
            printf("%d", qv.sec);
            break;
        }
        int _stg = qv.stg;
        A[_cur][_stg] = true;

        qv.sec++;
        qv.stg = _cur;
        if (!A[qv.cur][qv.stg]) {
            q.push(qv);
        }
        qv.stg = _stg;
        qv.cur = _cur + _stg;
        if ((qv.cur < 1050) && (!A[qv.cur][qv.stg])) {
            q.push(qv);
        }
        qv.cur = _cur - 1;
        if ((qv.cur >= 0) && (!A[qv.cur][qv.stg])) {
            q.push(qv);
        }
    }

    return 0;
}