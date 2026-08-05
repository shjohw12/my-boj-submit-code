using namespace std;

#include <stdio.h>
#include <algorithm>

#define MAX (500000)

int A[MAX + 1];
int B[MAX + 1];
int N, M;

int f(int l, int r, int v)
{
    int lv = A[l], rv = A[r];
    if ((v < lv) || (v > rv)) return 0;
    int ct = (l + r) / 2;
    int ctv = A[ct];
    if (lv == v) {
        if (rv == v) return (r - l + 1);
        if (ctv == v) return (ct - l + 1) + f(ct + 1, r - 1, v);
        if (ctv > v) return f(l + 1, ct - 1, v) + 1;
    }
    // lv < v
    if (ctv < v) {
        if (rv == v) return f(ct + 1, r - 1, v) + 1;
        return f(ct + 1, r - 1, v);
    }

    if (ctv == v) {
        if (rv == v) return (r - ct + 1) + f(l + 1, ct - 1, v);
        return f(l + 1, ct - 1, v) + f(ct + 1, r - 1, v) + 1;
    }

    // ctv > v
    return f(l + 1, ct - 1, v);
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
        printf("%d ", f(0, N - 1, B[i]));
    }

    return 0;
}