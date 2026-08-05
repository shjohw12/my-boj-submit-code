using namespace std;

#include <stdio.h>
#include <memory.h>
#include <stack>
#include <queue>

queue <int> q;
stack <int> s;
int A[100001];
int N, K;
int cur, tmp;

int main()
{
    scanf("%d %d", &N, &K);
    if (K <= N) {
        printf("%d\n", N - K);
        for (int i = N; i >= K; i--) {
            printf("%d ", i);
        }
        return 0;
    }

    memset(A, -1, sizeof(A));
    A[N] = 1;
    if (N > 0) {
        tmp = N - 1;
        A[tmp] = N;
        q.push(tmp);
    }
    if (N < 100000) {
        tmp = N + 1;
        A[tmp] = N;
        q.push(tmp);
    }
    if ((N) && (N <= 50000)) {
        tmp = N * 2;
        A[tmp] = N;
        q.push(tmp);
    }

    while (!q.empty()) {
        cur = q.front();
        q.pop();
        if (cur == K) {
            while (cur != N) {
                s.push(cur);
                cur = A[cur];
            }
            printf("%d\n", s.size());
            printf("%d ", N);
            while (!s.empty()) {
                printf("%d ", s.top());
                s.pop();
            }
            break;
        }

        tmp = cur - 1;
        if ((tmp >= 0) && (A[tmp] == -1)) {
            A[tmp] = cur;
            q.push(tmp);
        }
        tmp = cur + 1;
        if ((tmp <= 100000) && (A[tmp] == -1)) {
            A[tmp] = cur;
            q.push(tmp);
        }
        tmp = cur * 2;
        if ((tmp) && (tmp <= 100000) && (A[tmp] == -1)) {
            A[tmp] = cur;
            q.push(tmp);
        }
    }

    return 0;
}