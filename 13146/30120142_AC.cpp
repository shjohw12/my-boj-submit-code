#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> st(1); cin>>st[0];

    int res = 0;

    for (int i=2; i<=n; i++) {
        int a; cin>>a;

        int mn = a;

        if (sz(st) && st.back() < a) mn = st.back();

        while (sz(st) && st.back() < a) {
            st.pop_back();
        }

        res += a - mn;

        st.push_back(a);
    }

    if (sz(st) >= 2) res += st.front() - st.back();

    cout<<res<<'\n';

    return 0;
}