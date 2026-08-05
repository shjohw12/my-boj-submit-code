#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 2e6;

int mindiv[N+5];
int pinv[N+5];
short dp[1010][150150];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<int> prime;
    prime.pb(2);
    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        prime.pb(i);
        mindiv[i] = i;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
    int n; cin>>n;
    int A[1010];
    for (int i=1; i<=n; i++) cin>>A[i];
    int sz = zmrl(prime);
    for (int i=1; i<=n; i++) {
        for (int j=0; j<sz; j++) {
            dp[i][j] = 1;
        }
    }
    for (int i=0; i<sz; i++) {
        pinv[prime[i]] = i;
    }
    short res = 1;
    for (int i=n-1; i>=1; i--) {
        for (int j=i+1; j<=n; j++) {
            int x = A[j]-A[i];
            while (x>1) {
                int d = mindiv[x];
                while (x%d==0) x/=d;
                dp[i][pinv[d]] = max(dp[i][pinv[d]], short(dp[j][pinv[d]]+1));
                res = max(res, dp[i][pinv[d]]);
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}