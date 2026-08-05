#include <stdio.h>
using namespace std;
#define SIZE 250001
#define MAX(x, y) ( ((x) > (y)) ? (x) : (y) )

int L[SIZE];
int R[SIZE];
int n, c;
int main()
{
    scanf("%d %d", &n, &c);
    int prev;
    scanf(" %d", &prev);
    int res = 0;
    for (int i = 2; i <= n; i++) {
        int cur;
        scanf(" %d", &cur);
        int l = prev - cur, r = 0;
        if (l < 0) {
            r = -l;
            l += c;
        }
        else if (l > 0) r = -l + c;
        L[i] = L[i - 1] + l;
        R[i] -= (res += r);
        prev = cur;
    }
    for (int i = 1; i <= n; i++) R[i] += res;
    int residx = 1;
    for (int i = 2; i <= n; i++) {
        int cur = MAX(L[i], R[i]);
        if (cur < res) {
            res = cur;
            residx = i;
        }
    }
    printf("%d\n%d", residx, res);
    return 0;
}