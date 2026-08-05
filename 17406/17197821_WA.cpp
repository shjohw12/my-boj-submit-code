using namespace std;
#include <stdio.h>
#include <memory.h>
#include <limits.h>

#define SWAP(a, b) \
{ \
    int t = S[a]; \
    S[a] = S[b]; \
    S[b] = t; \
}

int A[51][51];
int T[51][51];
int R[6][3];
int S[6];
int n, m, k;
int rmin = INT_MAX;

void rotate(int r, int c, int s)
{
    for (int i = 1; i <= s; i++) {
        int t1 = T[r - i][c - i];
        for (int j = 0; j < 2 * i; j++) {
            T[r - i + j][c - i] = T[r - i + j + 1][c - i];
        }
        int t2 = T[r - i][c + i];
        for (int j = 0; j < 2 * i; j++) {
            T[r - i][c + i - j] = T[r - i][c + i - j - 1];
        }
        T[r - i][c - i + 1] = t1;
        t1 = T[r + i][c + i];
        for (int j = 0; j < 2 * i; j++) {
            T[r + i - j][c + i] = T[r + i - j - 1][c + i];
        }
        T[r - i + 1][c + i] = t2;
        for (int j = 0; j < 2 * i; j++) {
            T[r + i][c - i + j] = T[r + i][c - i + j + 1];
        }
        T[r + i][c + i - 1] = t1;
    }

    int min = INT_MAX;
    for (int i = 1; i <= n; i++) {
        int t = 0;
        int *p = T[i];
        for (int j = 1; j <= m; j++) {
            t += p[j];
        }
        if (t < min) min = t;
    }

    if (min < rmin) rmin = min;
}

void perm(int idx)
{
    if (idx == k) {
        memcpy(T, A, sizeof(A));
        for (int i = 0; i < k; i++) {
            int *p = R[S[i]];
            int r = p[0];
            int c = p[1];
            int s = p[2];
            rotate(r, c, s);
        }
        return;
    }
    perm(idx + 1);
    for (int i = idx + 1; i < k; i++) {
        SWAP(idx, i);
        perm(idx + 1);
        SWAP(idx, i);
    }
}

int main()
{
    scanf("%d %d %d", &n, &m, &k);

    for (int i = 1; i <= n; i++) {
        int *p = A[i];
        for (int j = 1; j <= m; j++) {
            getchar();
            scanf("%d", p + j);
        }
    }

    for (int i = 0; i < k; i++) {
        int *p = R[i];
        for (int j = 0; j < 3; j++) {
            getchar();
            scanf("%d", p + j);
        }
    }

    for (int i = 0; i < k; i++) S[i] = i;
    perm(0);
    printf("%d", rmin);

    return 0;
}