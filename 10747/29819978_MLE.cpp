#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<queue<int>> que;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s,t; cin>>s>>t;
    que.resize(sz(t));

    vector<int> v[26];
    for (int i=0; i<sz(t); i++) {
        v[ t[i] - 'a' ].push_back(i);
    }

    vector<bool> chk(sz(s));

    for (int i=0; i<sz(s); i++) {
        int cur = s[i] - 'a';
        if (sz(v[cur]) == 0) continue;

        vector<int> &u = v[cur];

        int here = -1;
        for (int le=0,ri=sz(v[cur])-1; le<=ri;) {
            int mid = (le+ri)/2;
            if (u[mid] == 0 || sz(que[ u[mid] - 1 ]) >= 1) {
                here = mid;
                le = mid+1;
            }
            else {
                ri = mid-1;
            }
        }

        if (~here) {
            que[ u[here] ].push(i);
        }

        if (sz(que[sz(t)-1])) {
            for (int i=0; i<sz(t); i++) {
                chk[que[i].front()] = 1;
                que[i].pop();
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