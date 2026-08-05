#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e3+5;
const int R = 1e4+7;

vector <int> idx[26];
vector <int> apart[nsize];
bool dp[nsize][nsize];
int main() {
    int i, n;
    char c;
    for (i = 1; (c = getchar()) != '\n'; i++) {
        idx[c - 'a'].pb(i);
    }
    n = i-1;
    for (i = 0; i < 26; i++) {
        vector <int> v = idx[i];
        auto j = v.begin();
        for (; j != v.end(); j++) {
            int l = *j;
            auto k = j;
            k++;
            for (; k != v.end(); k++) {
                apart[*k - l].pb(l);
            }
        }
    }
    int res = 0;
    for (i = 1; i <= n; i++) dp[i][i] = true;
    res += n;
    for (int a : apart[1]) dp[a][a+1] = true;
    res += apart[1].size();
    for (i = 2; i < n; i++) {
        for (int a : apart[i]) {
            if (dp[a+1][a+i-1]) {
                dp[a][a+i] = true;
                res = (res + 1) % R;
            }
        }
    }
    printf("%d", res);
    return 0;
}