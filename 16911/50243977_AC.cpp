#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

pair<int, int> qq[100100];

int par[100100];
int rnk[100100];


int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    return Find(par[x]);
}

vector<tuple<int, int, bool>> stk;

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        if (rnk[x] > rnk[y]) {
            swap(x, y);
        }
        par[x] = y;
        stk.emplace_back(x, y, rnk[x] == rnk[y]);
        if (rnk[x] == rnk[y]) {
            ++rnk[y];
        }
    }
    else {
        stk.emplace_back(-1, -1, -1);
    }
}


void rollback() {
    auto [x, y, b] = stk.back(); stk.pop_back();
    if (x != -1) {
        par[x] = -1;
        if (b) {
            --rnk[y];
        }
    }
}




int u, v;
int le, ri;

vector<array<int, 2>> edge[4 * 100100];

void add(int nidx, int st, int en) {
    if (st > ri || en < le || le > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        edge[nidx].push_back({ u,v });
        return;
    }

    int mid = (st + en) >> 1;
    add(nidx << 1, st, mid);
    add(nidx << 1 | 1, mid + 1, en);
}

vector<int> res;

void solve(int nidx, int st, int en) {
    // cout << nidx << ' ' << st << ' ' << en << endl;


    for (auto e : edge[nidx]) {
        Union(e[0], e[1]);
    }

    if (st == en) {
        if (qq[st].first != -1) {
            // cout << "**" << st << "**" << endl;
            int fx = Find(qq[st].first);
            int fy = Find(qq[st].second);
            res.push_back(fx == fy);
        }
    }
    else {
        int mid = (st + en) >> 1;
        solve(nidx << 1, st, mid);
        solve(nidx << 1 | 1, mid + 1, en);
    }

    for (auto e : edge[nidx]) {
        rollback();
    }
}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n, Q; cin >> n >> Q;

    unordered_map<int, int> mp;

    vector<array<int, 4>> live;

    memset(qq, -1, sizeof(qq));
    memset(par, -1, sizeof(par));

    for (int i = 0; i < Q; i++) {
        int t, a, b; cin >> t >> a >> b;
        --a, --b;
        if (a > b) {
            swap(a, b);
        }

        if (t == 1) {
            mp[a << 32 | b] = i;
        }
        else if (t == 2) {
            auto it = mp.find(a << 32 | b);
            live.push_back({ a,b,it->second, i });
            mp.erase(it);
        }
        else if (t == 3) {
            qq[i] = pair(a, b);
        }
        else {
            throw;
        }
    }

    for (auto [k, v] : mp) {
        int a = k >> 32;
        int b = k & ((1LL << 32) - 1);

        live.push_back({ a,b,v,Q - 1 });
    }


    for (auto x : live) {
        u = x[0], v = x[1], le = x[2], ri = x[3];

        add(1, 0, Q - 1);
    }

    solve(1, 0, Q - 1);

    for (auto x : res) {
        cout << x << '\n';
    }


    return 0;
}