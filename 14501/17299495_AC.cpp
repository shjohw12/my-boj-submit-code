#include <stdio.h>
using namespace std;
struct info {
    int time;
    int pay;
};
info A[16];
int n;
int max;
void f(int t, int p)
{
    if ((t <= n) && (t + A[t].time <= n + 1)) f(t + A[t].time, p + A[t].pay);
    else {
        if (p > max) max = p;
    }
    if (t < n) f(t + 1, p);
    else {
        if (p > max) max = p;
    }
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf(" %d %d", &(A[i].time), &(A[i].pay));
    }
    f(1, 0);
    printf("%d", max);
    return 0;
}