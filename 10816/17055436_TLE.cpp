using namespace std;

#include <stdio.h>
#include <algorithm>

#define MAX (500000)

int A[MAX + 1];
int B[MAX + 1];
int N, M;

int f(int l, int r, int v)
{
    if (l > r) return 0;
    int ct = (r + l) / 2;
    if (A[ct] == v) {
        int res = 1;
        for (int i = ct + 1;;i++) {
            if (A[i] != v) break;
            res++;
        }
        for (int i = ct - 1;;i--) {
            if (A[i] != v) break;
            res++;
        }
        return res;
    }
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
        printf("%d ", f(0, N - 1, B[i]));
    }

    return 0;
}