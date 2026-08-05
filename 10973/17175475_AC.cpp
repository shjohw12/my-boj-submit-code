using namespace std;
#include <stdio.h>
#include <algorithm>

int A[10001];
int N;

int main()
{
    scanf("%d", &N);
    for (int i = 1; i <= N; i++) {
        getchar();
        scanf("%d", A + i);
    }
    int t = A[N];
    int last_flag = 1;
    for (int i = N - 1; i > 0; i--) {
        if (A[i] < t) t = A[i];
        else {
            last_flag = 0;
            t = 0;
            int idx;
            for (int j = i + 1; j <= N; j++) {
                if ((A[j] < A[i]) && (A[j] > t)) {
                    t = A[j];
                    idx = j;
                }
            }
            t = A[i];
            A[i] = A[idx];
            A[idx] = t;
            sort(A + i + 1, A + N + 1);
            reverse(A + i + 1, A + N + 1);
            break;
        }
    }

    if (last_flag) printf("%d", -1);
    else {
        for (int i = 1; i <= N; i++) {
            printf("%d ", A[i]);
        }
    }

    return 0;
}