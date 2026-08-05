#include <stdio.h>
using namespace std;

int n, b;
int A[100001];
int left_plus[100001];
int left_minus[100001];
int right_plus[100001];
int right_minus[100001];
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
        if (dif >= 0) left_plus[dif]++;
        else left_minus[-dif]++;
    }
    dif = 0;
    for (int i = idx+1; i < n; i++) {
        if (A[i] < b) dif--;
        else dif++;
        if (dif >= 0) right_plus[dif]++;
        else right_minus[-dif]++;
    }
    int res = left_plus[0] + right_plus[0] + 1 + (left_plus[0] * right_plus[0]);
    if (idx > (n/2)) idx = n-1-idx;
    for (int i = 1; i <= idx; i++) res += left_plus[i] * right_minus[i] + left_minus[i] * right_plus[i];
    printf("%d", res);
    return 0;
}