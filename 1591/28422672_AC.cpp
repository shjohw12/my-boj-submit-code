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

int sz;
vector<vector<int> > V;
vector<vector<int> > vtxs;
vector<int> adj[2020];
int ind[2020];
int outd[2020];
vector<int> res;

void dfs(int cur) {
    while (sz(adj[cur])) {
        int nxt = adj[cur].back();
        adj[cur].pop_back();
        dfs(nxt);
    }
    res.pb(cur);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    V.resize(n-m+1);

    for (int tt=n-m+1, idx=0; tt; tt--, idx++) {
        vector<int> v(m);
        for (auto &i : v) cin>>i;
        V[idx] = v;
        int back = v.back();
        v.pop_back();
        vtxs.pb(v);
        v.pb(back);
        reverse(all(v));
        v.pop_back();
        reverse(all(v));
        vtxs.pb(v);
    }

    sort(all(vtxs));
    vtxs.erase(unique(all(vtxs)), vtxs.end());
    sz = sz(vtxs);


    for (auto &v : V) {
        int back = v.back();
        v.pop_back();
        int st = lower_bound(all(vtxs), v) - vtxs.begin();
        v.pb(back);
        reverse(all(v));
        v.pop_back();
        reverse(all(v));
        int en = lower_bound(all(vtxs), v) - vtxs.begin();
        adj[st].pb(en);
        ind[en]++;
        outd[st]++;
    }

    int st=-1, en=-1, cnt=0;
    for (int i=0; i<sz; i++) {
        if (ind[i] != outd[i]) {
            ++cnt;
            assert(abs(ind[i] - outd[i]) == 1);
            if (ind[i] > outd[i]) {
                en = i;
            }
            else {
                st = i;
            }
        }
    }
    assert(cnt == 0 || cnt == 2);
    if (cnt == 2) {
        assert(st >= 0 && en >= 0);
    }

    if (st == -1) st = 0;
    dfs(st);

    reverse(all(res));
    for (auto &j : vtxs[res[0]]) cout<<j<<' ';

    for (int i=1; i<sz(res); i++) {
        cout<<vtxs[res[i]].back()<<' ';
    }
    cout<<'\n';
    return 0;
}