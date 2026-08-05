#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<pi> node[100100 * 4];
pi query[100100];
int par[100100];
int rnk[100100];
vector<pi> st;

int Find(int x) {
    while (par[x] != -1) x = par[x];
    return x;
}

bool Union(int a, int b) {
    a = Find(a), b = Find(b);
    if (a == b) return 0;
    if (rnk[a] > rnk[b]) swap(a, b);
    par[a] = b;
    if (rnk[a] == rnk[b]) {
        ++rnk[b]; st.push_back(pi(a, -b));
    }
    else {
        st.push_back(pi(a, b));
    }
    return 1;
}

void add(int nidx, int st, int en, int le, int ri, pi x) {
    if (st > en || en < le || st > ri || le > ri) return;
    if (le <= st && en <= ri) {
        node[nidx].push_back(x);
        return;
    }
    add(nidx << 1, st, (st + en) / 2, le, ri, x);
    add(nidx << 1 | 1, (st + en) / 2 + 1, en, le, ri, x);
}

void rollback() {
    auto [a, b] = st.back(); st.pop_back();
    assert(par[a] == abs(b));
    assert(par[abs(b)] == -1);
    par[a] = -1;
    if (b < 0) {
        --rnk[-b];
    }
}

void solve(int nidx, int st, int en) {
    if (st > en) return;
    int cnt = 0;
    for (auto x : node[nidx]) {
        cnt += Union(x.first, x.second);
    }
    if (st == en) {
        cout << (Find(query[st].first) == Find(query[st].second)) << '\n';
        while (cnt--) rollback();
        return;
    }

    solve(nidx << 1, st, (st + en) / 2);
    solve(nidx << 1 | 1, (st + en) / 2 + 1, en);
    while (cnt--) rollback();
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, M; cin >> n >> M;

    int q = 0;
    map<pi, vector<pi>> live;
    while (M--) {
        int t, a, b; cin >> t >> a >> b;
        if (a > b) swap(a, b);
        if (t == 1) {
            live[pi(a, b)].push_back(pi(q + 1, 0));
        }
        else if (t == 2) {
            live[pi(a, b)].back().second = q;
        }
        else if (t == 3) {
            ++q;
            query[q] = pi(a, b);
        }
        else throw;
    }

    for (auto &[x, v] : live) {
        if (sz(v) && v.back().second == 0) v.back().second = q;
        for (auto seg : v) add(1, 1, q, seg.first, seg.second, x);
    }

    memset(par, -1, sizeof(par));

    solve(1, 1, q);

    return 0;
}