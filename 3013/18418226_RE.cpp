#include <stdio.h>
using namespace std;

int n, b;
int A[100000];
int left[100000];
int right[100000];
int main()
{
    scanf("%d %d", &n, &b);
    int idx;
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        A[i] = t;
        if (t == b) idx = i;
    }
    int dif = 0;
    for (int i = idx-1; i >= 0; i--) {
        if (A[i] < b) dif--;
        else dif++;
        left[dif]++;
    }
    dif = 0;
    for (int i = idx+1; i < n; i++) {
        if (A[i] < b) dif--;
        else dif++;
        right[dif]++;
    }
    int res = left[0] + right[0] + 1 + (left[0] * right[0]);
    if (idx > (n/2)) idx = n-1-idx;
    for (int i = 1; i <= idx; i++) res += left[i] * right[-i] + left[-i] * right[i];
    printf("%d", res);
    return 0;
}