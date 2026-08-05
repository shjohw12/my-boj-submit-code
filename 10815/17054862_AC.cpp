using namespace std;

#include <stdio.h>
#include <algorithm>

#define MAX (500000)

int A[MAX + 1];
int B[MAX + 1];
int N, M;

bool f(int l, int r, int v)
{
    if (l > r) return false;
    int ct = (r + l) / 2;
    if (A[ct] == v) return true;
    else if (A[ct] > v) return f(l, ct - 1, v);
    else return f(ct + 1, r, v);
}

int main()
{
    scanf("%d", &N);
    for (int i = 0; i < N; i++) {
        getchar();
        scanf("%d", A + i);
    }
    scanf("%d", &M);
    for (int i = 0; i < M; i++) {
        getchar();
        scanf("%d", B + i);
    }
    sort(A, A + N);
    for (int i = 0; i < M; i++) {
        if (f(0, N - 1, B[i])) printf("1 ");
        else printf("0 ");
    }

    return 0;
}