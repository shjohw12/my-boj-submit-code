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
    int n,L; cin>>n>>L;
    deque<pii> dq;
    for (int i=1; i<=n; i++) {
        while (dq.size() && dq.front().se<=i-L) dq.pop_front();
        int a; cin>>a;
        while (dq.size() && dq.back().fi>=a) dq.pop_back();
        dq.pb({a,i});
        cout<<dq.front().fi<<' ';
    }
    cout<<'\n';
    return 0;
}