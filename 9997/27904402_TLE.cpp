#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<vector<bool> > chk(n, vector<bool>(26, 0));
    for (int i=0; i<n; i++) {
        string s; cin>>s;
        for (auto &j : s) {
            chk[i][j-'a'] = 1;
        }
    }
    int res = 0;
    for (int msk=1; msk<1<<n; msk++) {
        vector<bool> chk2(26, 0);
        int cnt = 0;
        for (int i=0; i<n; i++) {
            if (msk & (1<<i)) {
                for (int j=0; j<26; j++) {
                    if (chk[i][j]) {
                        if (!chk2[j]) {
                            chk2[j] = 1;
                            if (++cnt == 26) break;
                        }
                    }
                }
                if (cnt == 26) break;
            }
        }
        if (cnt == 26) ++res;
    }
    cout<<res<<'\n';
    return 0;
}