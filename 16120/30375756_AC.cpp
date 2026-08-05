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

    string s; cin>>s;
    string st;


    for (auto i : s) {
        st.push_back(i);
        while (sz(st) >= 4 && st.substr(sz(st) - 4) == "PPAP") {
            st.pop_back();
            st.pop_back();
            st.pop_back();
            st.pop_back();
            st.push_back('P');
        }
    }
    cout<<(st == "P" ? "PPAP" : "NP")<<'\n';

    return 0;
}