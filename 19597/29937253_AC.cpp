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
        vector<int> res(n);
        for (int i=0; i<n; i++) {
            for (int j=0; j<i; j++) {
                if (v[i] < v[j]) {
                    res[i] = 1;
                    reverse(all(v[i]));
                    break;
                }
            }
            if (res[i] == 1) continue;
            set<string,greater<string>> se;
            se.insert(v[i]);
            for (int j=i+1; j<n; j++) {
                string s = v[j];
                reverse(all(s));

                if (s < *se.begin() && v[j] < *se.begin()) {
                    res[i] = 1;
                    break;
                }

                if (s < *se.begin()) {
                    se.insert(v[j]);
                }
                else if (v[j] < *se.begin()) {
                    se.insert(s);
                }
                else {
                    se.insert(min(s, v[j]));
                }
            }
            if (res[i]) reverse(all(v[i]));
        }
        for (int i=0; i<n; i++) cout<<res[i];
        cout<<'\n';
    }
    return 0;
}