#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,T; cin>>n>>T;
    for (int i=1; i<=n; i++) {
        cin>>A[i].first>>A[i].second;
    }

    vector<pi> st;

    int res = n;

    for (int i=1; i<=n; i++) {
        st.push_back(A[i]);
        while (sz(st) >= 2) {
            auto x = st.back(); st.pop_back();
            auto y = st.back(); st.pop_back();
            if (y.second > x.second && (x.first - y.first) <= T * (y.second - x.second)) {
                --res;
                st.push_back(x);
            }
            else {
                st.push_back(y);
                st.push_back(x);
                break;
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}