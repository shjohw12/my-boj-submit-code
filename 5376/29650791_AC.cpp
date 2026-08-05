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
        reverse(all(s));
        s.pop_back(); s.pop_back();
        reverse(all(s));
        string out,all;
        bool chk = 0;
        for (auto i : s) {
            if (i == '(') {
                chk = 1;
            }
            else if (i != ')') {
                all.push_back(i);
                if (!chk) out.push_back(i);
            }
        }
        int x = 0, y = 1;
        if (chk) {
            int n = sz(all);
            int m = sz(out);
            for (int tt=n; tt; tt--) y *= 10;
            int t = 1;
            for (int tt=m; tt; tt--) t *= 10;
            y -= t;
            x = stoll(all);
            if (sz(out)) x -= stoll(out);
        }
        else {
            if (sz(all)) x = stoll(all);
            y = 1;
            int n = sz(all);
            for (int tt=n; tt; tt--) y *= 10;
        }
        int g = gcd(x,y);
        x/=g, y/=g;
        cout<<x<<'/'<<y<<'\n';
    }
    return 0;
}