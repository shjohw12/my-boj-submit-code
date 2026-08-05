using namespace std;
#include <stdio.h>

#define SWAP(a, b) \
{ \
    int t = A[a]; \
    A[a] = A[b]; \
    A[b] = t; \
}

int N;
int A[9];

void f(int idx)
{
    if (idx == N) {
        for (int i = 1; i <= N; i++) {
            printf("%d ", A[i]);
        }
        printf("\n");
        return;
    }
    f(idx + 1);
    for (int i = idx + 1; i <= N; i++) {
        SWAP(idx, i);
        int t = A[i];
        for (int j = i; j > idx + 1; j--) {
            A[j] = A[j - 1];
        }
        A[idx + 1] = t;
        f(idx + 1);
        t = A[idx + 1];
        for (int j = idx + 1; j < i; j++) {
            A[j] = A[j + 1];
        }
        A[i] = t;
        SWAP(idx, i);
    }
}

int main()
{
    scanf("%d", &N);
    for (int i = 1; i <= N; i++) {
        A[i] = i;
    }
    f(1);

    return 0;
}