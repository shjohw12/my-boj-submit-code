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
};

queue < q_value > q;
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
    qv.cur = -1;
    q.push(qv);

    while (!q.empty()) {
        qv = q.front();
        q.pop();
        int n = qv.cur;
        if ((!A[n].empty()) || n == -1) continue;
        int pr = qv.prev;
        if (q.front().cur == -1) {
            A[n].swap(A[pr]);
            A[n].push_back(n);
            A[pr].push_back(0);
        }
        else {
            A[n] = A[pr];
            A[n].push_back(n);
        }
        if (n == K) {
            printf("%d\n", A[n].size() - 1);
            print_point(n);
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
        qv.cur = -1;
        q.push(qv);
    }

    return 0;
}