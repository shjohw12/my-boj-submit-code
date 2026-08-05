#include<bits/stdc++.h>
#define int long long
// #define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


double dp[1<<20];
double dist[20][20];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n; cin>>n;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            cin>>dist[i][j];
            dist[i][j]/=100;
        }
    }
    dp[0] = 1;
    for (int i=0; i<n; i++) {
        for (int j=(1<<n)-1; j; j--) {
            if (__builtin_popcount(j) != i+1) continue;
            for (int bit=0; bit<n; bit++) {
                if (j & (1<<bit)) {
                    dp[j] = max(dp[j], dp[j^(1<<bit)]*dist[i][bit]);
                }
            }
        }
    }
    cout<<dp[(1<<n)-1]*100<<'\n';
    return 0;
}