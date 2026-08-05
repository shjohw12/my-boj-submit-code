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

    int n; string s; cin>>n>>s;
    int res = min(count(all(s), 'R'), count(all(s), 'B'));

    for (int i=1; i<n; i++) {
        if (s[i] != s[0]) {
            res = min(res, int(count(s.begin()+i, s.end(), s[0])));
            break;
        }
    }

    for (int i=n-1; i>=0; i--) {
        if (s[i] != s[n-1]) {
            res = min(res, int(count(s.begin(), s.begin()+i+1, s[n-1])));
            break;
        }
    }

    cout<<res<<'\n';

    return 0;
}