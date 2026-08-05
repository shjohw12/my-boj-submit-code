#include <stdio.h>
#include <limits.h>
#include <queue>

using namespace std;

char A[20];
int N;
int MAX = INT_MIN;
queue <pair <int, int>> q;

int OP(int l, int r, char o)
{
    if (o == '+') return l + r;
    if (o == '-') return l - r;
    return l * r;
}

int main()
{
    scanf("%d", &N);
    getchar();
    for (int i = 1; i <= N; i++) {
        scanf("%c", A + i);
    }

    if (N == 1) {
        printf("%d", A[1] - '0');
        return 0;
    }
    A[0] = '+';
    q.push(make_pair(0, -1));
    while (!q.empty()) {
        int val = q.front().first;
        int idx = q.front().second;
        q.pop();
        if (idx == N) {
            if (val > MAX) MAX = val;
            continue;
        }
        int t1 = OP(val, A[idx + 2] - '0', A[idx + 1]);
        q.push(make_pair(t1, idx + 2));
        if (idx + 4 > N) continue;
        t1 = OP(A[idx + 2] - '0', A[idx + 4] - '0', A[idx + 3]);
        t1 = OP(val, t1, A[idx + 1]);
        q.push(make_pair(t1, idx + 4));
    }
    printf("%d", MAX);
    return 0;
}