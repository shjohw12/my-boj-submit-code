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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    string S[105];
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>S[i];
    int res = 1;
    for (int i=2; i<=n; i++) {
        if (S[i][0] != S[i-1][0]) {
            res = 0;
            break;
        }
    }
    cout<<res<<'\n';
    return 0;
}