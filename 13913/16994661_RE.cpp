using namespace std;

#include <stdio.h>
#include <malloc.h>
#include <memory.h>
#include <stack>
#include <queue>

queue <int> q;
stack <int> s;
int N, K, size;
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

    size = (K > 50000) ? (100001) : (K * 2);
    int *A = (int *)malloc(sizeof(int) * size);
    memset(A, -1, size * sizeof(A));
    A[N] = 0;
    q.push(N);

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
        if ((tmp < size) && (A[tmp] == -1)) {
            A[tmp] = cur;
            q.push(tmp);
        }
        tmp = cur * 2;
        if ((tmp) && (tmp < size) && (A[tmp] == -1)) {
            A[tmp] = cur;
            q.push(tmp);
        }
    }

    free(A);
    return 0;
}