#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

char A[1005], B[1005];
int dp[1035][1035], prv[1035];
queue <pii> q[4], tmp;

int f(char c) {
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    return 3;
}

char g(int i) {
    if (i == 0) return 'A';
    if (i == 1) return 'C';
    if (i == 2) return 'G';
    return 'T';
}

int main() {
    int k,n,m; scanf("%d %d %s %d %s", &k, &n, A+1, &m, B+1);
    int len = 0;
    for (int i=n; i>=1; i--) {
        for (int j=m; j>=1; j--) {
            int cnt = prv[j] = 0;
            for (int x=1; x<=k+1; x++) {
                if (i+x <= n) prv[j] = max(prv[j], dp[i+x][j]);
                if (j+x <= m) cnt = max(cnt, prv[j+x]);
            }
            if (A[i] == B[j]) {
                len = max(len, dp[i][j]=cnt+1);
            }
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (dp[i][j] == len) {
                q[f(A[i])].push({i, j});
                dp[i][j] = 0;
            }
        }
    }
    string res;
    while (len--) {
        for (int i=0, flag=-1; i<4; i++) {
            if (flag<0 && q[i].size()) {
                flag = i;
                res.pb(g(i));
            }
            while (q[i].size()) {
                if (i==flag) tmp.push(q[i].front());
                q[i].pop();
            }
        }
        while (tmp.size()) {
            pii p = tmp.front();
            tmp.pop();
            for (int i=p.fi+1; i<=min(n, p.fi+k+1); i++) {
                for (int j=p.se+1; j<=min(m, p.se+k+1); j++) {
                    if (dp[i][j] == len) {
                        dp[i][j] = 0;
                        q[f(A[i])].push({i, j});
                    }
                }
            }
        }
    }
    cout << res;
    return 0;
}