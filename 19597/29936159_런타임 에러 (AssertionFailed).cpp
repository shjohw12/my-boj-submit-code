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
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        vector<string> v(n);
        for (auto &i : v) cin>>i;
        vector<int> res;
        for (int i=0; i<n; i++) {
            int x = 0;
            for (int j=0; j<i; j++) {
                if (v[i] < v[j]) {
                    x = 1;
                    break;
                }
            }
            for (int j=i+1; j<n && x == 0; j++) {
                string s = v[j];
                reverse(all(s));
                if (v[j] < v[i] && s < v[i]) {
                    x = 1;
                    break;
                }
            }
            res.push_back(x);
            if (x) reverse(all(v[i]));
        }
        assert(is_sorted(all(v)));
        for (auto i : res) cout<<i;
        cout<<'\n';
    }
    return 0;
}