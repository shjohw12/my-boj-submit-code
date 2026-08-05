#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int cur=0;
    int res=0;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (cur==a) {
            cur=(cur+1)%3;
            res++;
        }
    }
    cout<<res<<'\n';
    return 0;
}