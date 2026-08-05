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
    map<char,int> ma;

    while (n--) {
        string s; cin>>s;
        reverse(all(s));
        for (int i=0, j=1; i<sz(s); i++, j*=10) {
            ma[s[i]] += j;
        }
    }

    vector<int> v;

    for (auto [_,i] : ma) {
        v.push_back(i);
    }

    sort(all(v), greater<int>());

    int res = 0;

    for (int i=0, j=9; i<sz(v); i++, j--) {
        res += v[i] * j;
    }

    cout<<res<<'\n';

    return 0;
}