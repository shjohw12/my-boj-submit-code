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

    string s,t; cin>>s>>t;

    while (sz(s) < sz(t)) {
        if (t.back() == 'A') t.pop_back();
        else {
            t.pop_back();
            reverse(all(t));
        }
    }

    cout<<(s == t ? 1 : 0)<<'\n';


    return 0;
}