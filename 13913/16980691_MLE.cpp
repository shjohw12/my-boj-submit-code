using namespace std;

#include <stdio.h>
#include <vector>
#include <queue>

#define print_point(X) \
{ \
    vector <int>::iterator iter; \
    for (iter = A[X].begin(); iter != A[X].end(); iter++) { \
        printf("%d ", *iter); \
    } \
}

struct q_value {
    int cur;
    int prev;
    int sec;
};

vector <int> A[100001];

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

    A[N].push_back(N);
    queue < q_value > q;
    q_value qv;
    qv.prev = N;
    qv.cur = N - 1;
    qv.sec = 1;
    if (N > 0) q.push(qv);
    qv.cur = N + 1;
    if (N < 100000) q.push(qv);
    qv.cur = N * 2;
    if (N <= 50000) q.push(qv);

    while (!q.empty()) {
        qv = q.front();
        q.pop();
        int n = qv.cur;
        if (!A[n].empty()) continue;
        int s = qv.sec;
        A[n] = A[qv.prev];
        A[n].push_back(qv.cur);
        if (n == K) {
            printf("%d\n", A[n].size() - 1);
            print_point(n);
            break;
        }
        qv.prev = n;
        qv.sec = s + 1;
        qv.cur = n - 1;
        if (n > 0) q.push(qv);
        qv.cur = n + 1;
        if (n < 100000) q.push(qv);
        qv.cur = n * 2;
        if (n <= 50000) q.push(qv);
    }

    return 0;
}