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

    int n,k; cin>>n>>k;
    string s; cin>>s;

    vector<int> st;

    for (int i=0; i<n; i++) {
        int cur = s[i] - '0';
        while (sz(st) && st.back() < cur && k) {
            st.pop_back();
            --k;
        }
        st.push_back(cur);
    }

    while (k--) st.pop_back();

    for (auto i : st) cout<<i;

    cout<<'\n';


    return 0;
}