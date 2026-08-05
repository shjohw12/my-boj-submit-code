#include <stdio.h>
using namespace std;

int con_taker[101];
int con_giver[101];
int seq[101];
int num[101];
int n, k;
int connum = 1;
int res = 0;
int main()
{
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= k; i++) {
        int t;
        scanf(" %d", &t);
        seq[i] = t;
        num[t]++;
    }
    for (int i = 1; i <= k; i++) {
        int t = seq[i];
        if (!con_giver[t]) {
            if (connum > n) {
                int minwork = con_giver[1];
                int minplace = 1;
                for (int j = 2; j <= n; j++) {
                    if (num[con_taker[j]] < num[minwork]) {
                        minwork = con_taker[j];
                        minplace = j;
                    }
                }
                con_giver[minwork] = 0;
                con_giver[t] = minplace;
                con_taker[minplace] = t;
                res++;
            }
            else {
                con_taker[connum] = t;
                con_giver[t] = connum;
                connum++;
            }
        }
        num[t]--;
    }
    printf("%d", res);
    return 0;
}