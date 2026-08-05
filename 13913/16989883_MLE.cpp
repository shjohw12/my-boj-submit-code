using namespace std;

#include <stdio.h>
#include <stack>
#include <queue>

struct q_value {
    int cur;
    int prev;
};

queue < q_value > q;
stack <int> s;
int A[100001];

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);
    if (K <= N) {
        printf("%d\n", N - K);
        for (int i = N; i >= K; i--) {
            printf("%d ", i);
        }
        return 0;
    }

    A[N] = 1;
    q_value qv;
    qv.prev = N;
    if (N > 0) {
        qv.cur = N - 1;
        q.push(qv);
    }
    if (N < 100000) {
        qv.cur = N + 1;
        q.push(qv);
    }
    if (N <= 50000) {
        qv.cur = N * 2;
        q.push(qv);
    }

    while (!q.empty()) {
        qv = q.front();
        q.pop();
        int n = qv.cur;
        if ((n < 0) || (n > 100000) || (A[n])) continue;
        int pr = qv.prev;
        A[n] = pr;
        if (n == K) {
            while (pr != N) {
                s.push(pr);
                pr = A[pr];
            }
            printf("%d\n", s.size() + 1);
            printf("%d ", N);
            while (!s.empty()) {
                printf("%d ", s.top());
                s.pop();
            }
            printf("%d", K);
            break;
        }

        qv.prev = n;
        if (n > 0) {
            qv.cur = n - 1;
            q.push(qv);
        }
        if (n < 100000) {
            qv.cur = n + 1;
            q.push(qv);
        }
        if (n <= 50000) {
            qv.cur = n * 2;
            q.push(qv);
        }
    }

    return 0;
}