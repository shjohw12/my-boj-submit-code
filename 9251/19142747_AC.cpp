#include <bits/stdc++.h>
using namespace std;
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
const int Size = 1e3+2;

char s1[Size];
char s2[Size];
int dp[Size][Size];
int main() {
    scanf("%s %s", s1+1, s2+1);
    int l1 = strlen(s1+1), l2 = strlen(s2+1);
    for (int i = 1; i <= l1; i++) {
        for (int j = 1; j <= l2; j++) {
            if (s1[i] == s2[j]) dp[i][j] = dp[i-1][j-1] + 1;
            else dp[i][j] = Max(dp[i-1][j-1], Max(dp[i][j-1], dp[i-1][j]));
        }
    }
    printf("%d", dp[l1][l2]);
    return 0;
}