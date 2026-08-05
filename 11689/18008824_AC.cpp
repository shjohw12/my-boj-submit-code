#include <stdio.h>
#include <math.h>
using namespace std;

long long primeFactor[10000000];
long long C[10000000];
int pfnum = 0;
int count;
long long tn;
long long res;
bool sum;

void comb(int idx, int cnt, int lev)
{
    if (cnt == 0) {
        long long dv = C[1];
        for (int i = 2; i <= count; i++) dv *= C[i];
        if (sum) res += (tn / dv); else res -= (tn / dv);
        return;
    }
    for (int i = idx; i <= pfnum - cnt + 1; i++) {
        C[lev] = primeFactor[i];
        comb(i + 1, cnt - 1, lev + 1);
    }
}

int main()
{
    long long n;
    scanf("%lld", &n);
    if (n == 1) {
        printf("1");
        return 0;
    }
    tn = n;
    int lim = sqrt(tn);
    for (int i = 2; i <= lim; i++) {
        if (tn % i == 0) {
            while (tn % i == 0) tn /= i;
            primeFactor[++pfnum] = i;
            lim = sqrt(tn);
        }
    }
    if (tn != 1) primeFactor[++pfnum] = tn;

    tn = primeFactor[1];
    for (int i = 2; i <= pfnum; i++) tn *= primeFactor[i];
    res = tn;
    for (int i = 1; i <= pfnum; i++) res -= (tn / primeFactor[i]);
    sum = true;
    for (int i = 2; i < pfnum; i++) {
        count = i;
        comb(1, i, 1);
        sum ^= true;
    }
    if (pfnum != 1) {
        if (sum) res += 1; else res -= 1;
    }
    printf("%lld", res * (n / tn));
    return 0;
}