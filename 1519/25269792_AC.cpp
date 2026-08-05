#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[1001001];

int s2i(string s) {
    int ret = 0;
    for (auto &c : s) {
        ret = ret*10 + (c-'0');
    }
    return ret;
}

string i2s(int i) {
    string ret;
    while (i>0) {
        ret.pb((i%10)+'0');
        i/=10;
    }
    reverse(ahen(ret));
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=10; i<=n; i++) {
        string s = i2s(i);
        int sz = zmrl(s);
        for (int j=1; j<sz&&dp[i]==0; j++) {
            for (int k=0; k<=sz-j; k++) {
                int a = s2i(s.substr(k, j));
                if (a==0) continue;
                if (dp[i-a]==0) {
                    if (dp[i]==0) dp[i] = a;
                    else dp[i]=min(dp[i], a);
                }
            }
        }
    }
    int res = dp[n]==0 ? -1 : dp[n];
    cout<<res<<'\n';
    return 0;
}