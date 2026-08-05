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

    set<int,greater<int>> se[26];

    vector<list<int>> que(sz(t));

    se[ t[0] - 'a' ].insert(0);

    vector<bool> chk(sz(s));

    for (int i=0; i<sz(s); i++) {
        int cur = s[i] - 'a';
        if (sz(se[cur]) == 0) continue;

        int idx = *se[cur].begin();

        que[idx].push_back(i);

        if (idx != 0 && sz(que[idx-1]) == sz(que[idx])) {
            se[cur].erase(idx);
        }

        if (idx != sz(t) - 1 && sz(que[idx]) > sz(que[idx + 1])) {
            se[ t[idx + 1] - 'a' ].insert(idx + 1);
        }

        if (sz(que[sz(t)-1])) {
            for (int j=0; j<sz(t); j++) {
                chk[ que[j].front() ] = 1;
                que[j].pop_front();
            }
        }
    }

    for (int i=0; i<sz(s); i++) {
        if (chk[i]) continue;
        cout<<s[i];
    }

    cout<<'\n';

    return 0;
}