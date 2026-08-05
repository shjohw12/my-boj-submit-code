#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];

    vector<int> st;

    int res = 0;

    for (int i=1; i<=n; i++) {
        while (sz(st) && st.back() <= A[i]) {
            st.pop_back();
        }
        if (sz(st)) res += st.back() - A[i];
        st.push_back(A[i]);
    }

    st.clear();

    for (int i=n; i>=1; i--) {
        while (sz(st) && st.back() <= A[i]) {
            st.pop_back();
        }
        if (sz(st)) res += st.back() - A[i];
        st.push_back(A[i]);
    }

    cout<<res<<'\n';

    return 0;
}