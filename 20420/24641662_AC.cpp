#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};

struct edge {
    int st,en,L,R;
};

int ctoi(char c) {
    if (c=='U') return 0;
    if (c=='L') return 1;
    if (c=='D') return 2;
    return 3;
}

int dp[22525][1515];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    char A[155][155];
    for (int i=0; i<n; i++) cin>>A[i];
    vector<edge> v;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (i==n-1 && j==m-1) break;
            for (int k=0; k<4; k++) {
                int d = (ctoi(A[i][j])+k)%4;
                int ii = i+dx[d], jj = j+dy[d];
                if (ii < 0 || ii >= n || jj < 0 || jj >= m) continue;
                if (!k) {
                    v.pb( {i*m+j, ii*m+jj, 0, 0} );
                }
                else {
                    v.pb( {i*m+j, ii*m+jj, k, 0} );
                    v.pb( {i*m+j, ii*m+jj, 0, 4-k} );
                }
            }
        }
    }
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int i=1; i<n*m; i++) {
        for (auto &e : v) {
            int st = e.st, en = e.en, L = e.L, R = e.R;
            for (int j=0; j+L<=min(3*i, k); j++) {
                if (dp[st][j] == -1) continue;
                if (dp[en][j+L] == -1) dp[en][j+L] = dp[st][j] + R;
                else dp[en][j+L] = min(dp[en][j+L], dp[st][j] + R);
                if (en == n*m-1 && dp[en][j+L] <= k) {
                    cout<<"Yes\n";
                    return 0;
                }
            }
        }
        if (i > k) {
            cout<<"No\n";
            return 0;
        }
    }
    cout<<"No\n";
    return 0;
}