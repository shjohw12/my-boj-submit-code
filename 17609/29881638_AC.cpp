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

    int TC; cin>>TC;
    string s;
    for (int tc=1; tc<=TC; tc++) {
        cin>>s;
        string t=s;
        reverse(all(t));
        if (s==t) {
            cout<<0<<'\n';
            continue;
        }
        int n = sz(s);
        int res = 2;
        for (int i=0; i<n; i++) {
            if (s[i] != t[i]) {
                string x = s.substr(0, i) + s.substr(i+1);
                string y = x;
                reverse(all(y));
                if (x == y) {
                    res = 1;
                    break;
                }
                x = s.substr(0, n-1-i) + s.substr(n-i);
                y = x;
                reverse(all(y));
                if (x == y) {
                    res = 1;
                    break;
                }
                break;
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}