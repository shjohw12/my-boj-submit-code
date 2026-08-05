#include <stdio.h>
#include <queue>

using namespace std;

int A[100001];

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);
    if (K <= N) {
        printf("%d", N - K);
        return 0;
    }

    A[N] = 1;
    queue < pair < int, int > > q;
    if (N > 0) q.push(make_pair(N - 1, 1));
    if (N < 100000) q.push(make_pair(N + 1, 1));
    if (N <= 50000) q.push(make_pair(N * 2, 1));

    while (!q.empty()) {
        pair < int, int > p = q.front();
        q.pop();
        int n = p.first;
        if (A[n]) continue;
        int s = p.second;
        if (n == K) {
            printf("%d", s);
            break;
        }
        A[n] = s;
        if (n > 0) q.push(make_pair(n - 1, s + 1));
        if (n < 100000) q.push(make_pair(n + 1, s + 1));
        if (n <= 50000) q.push(make_pair(n * 2, s + 1));
    }

    return 0;
}