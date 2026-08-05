#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;

char s1[nmax], s2[nmax];
int dp[nmax][nmax];
int main() {
    scanf("%s\n%s", s1, s2);
    int l1 = strlen(s1), l2 = strlen(s2);
    for (int i = 0; i < l1; i++) {
        if (s1[i] == s2[0]) {
            for (int j = i; j < l1; j++) dp[0][j] = 1;
            break;
        }
    }
    for (int i = 0; i < l2; i++) {
        if (s2[i] == s1[0]) {
            for (int j = i; j < l2; j++) dp[j][0] = 1;
            break;
        }
    }
    for (int i = 1; i < l2; i++) {
        for (int j = 1; j < l1; j++) {
            if (s2[i] == s1[j]) dp[i][j] = dp[i-1][j-1] + 1;
            else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    int r = l2 - 1, c = l1 - 1;

    stack <char> res;
    while (r >= 0 && c >= 0) {
        if (s1[c] == s2[r]) {
            res.push(s1[c]);
            r--, c--;
        }
        else {
            if (r == 0 && c == 0) break;
            else if (r == 0) c--;
            else if (c == 0) r--;
            else {
                if (dp[r-1][c] > dp[r][c-1]) r--;
                else c--;
            }
        }
    }
    printf("%d\n", dp[l2-1][l1-1]);
    while (!res.empty()) {
        printf("%c", res.top());
        res.pop();
    }
    return 0;
}