#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 100100;
const int M = 500500;

vector<pi> zip;

vector<pi> adj[N];
int in[N], low[N];
int num;
vector<int> edge;
vector<int> cut;

struct Node {
    bool iscut, isbridge;
    vector<int> adj;
} bct[N<<1];

int bct_num;
int edge2bct[M];
int vtx2bct[N];

void dfs(int cur, int p = -1) {
    low[cur] = in[cur] = ++num;

    int chd = 0;
    bool flag = 0;

    for (auto [nxt,idx] : adj[cur]) {
        if (nxt == p || in[cur] < in[nxt]) continue;

        edge.push_back(idx);

        if (!in[nxt]) {
            ++chd;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);

            // bcc
            if (in[cur] <= low[nxt]) {
                flag = 1;
                ++bct_num;
                while (edge.back() != idx) {
                    vtx2bct[zip[edge.back()].first] = vtx2bct[zip[edge.back()].second] = bct_num;
                    edge2bct[edge.back()] = bct_num;
                    edge.pop_back();
                }
                vtx2bct[zip[idx].first] = vtx2bct[zip[idx].second] = bct_num;
                edge2bct[idx] = bct_num;
                edge.pop_back();

                // bridge
                if (in[cur] < low[nxt]) {
                    bct[bct_num].isbridge = 1;
                }
            }
        }
        else {
            low[cur] = min(low[cur], in[nxt]);
        }
    }

    // cut
    if (flag || chd >= 2) {
        cut.push_back(cur);
    }
};

int table[25][N<<1];
pi euler[N<<1];
int lv[N<<1];

void make_tree(int cur) {
    assert(cur <= bct_num);
    euler[cur].first = ++num;
    for (auto nxt : bct[cur].adj) {
        if (nxt == table[0][cur] || lv[nxt]) continue;
        table[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        make_tree(nxt);
    }
    euler[cur].second = ++num;
}

int getlca(int a, int b) {
    if (lv[a] > lv[b]) swap(a, b);

    for (int i=24; i>=0; i--) {
        if (lv[table[i][b]] >= lv[a]) b = table[i][b];
    }

    if (a == b) return a;

    for (int i=24; i>=0; i--) {
        if (lv[table[i][a]] != lv[table[i][b]]) {
            a = table[i][a], b = table[i][b];
        }
    }

    return table[0][a];
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,E; cin>>n>>E;

    zip.resize(E);

    for (auto &i : zip) {
        cin>>i.first>>i.second;
        if (i.first > i.second) swap(i.first, i.second);
    }

    sort(all(zip));

    for (int i=0; i<E; i++) {
        auto [a,b] = zip[i];
        adj[a].push_back(pi(b, i));
        adj[b].push_back(pi(a, i));
    }

    dfs(1);

    for (auto i : cut) {
        ++bct_num;
        bct[bct_num].iscut = 1;
        vtx2bct[i] = bct_num;

        for (auto [_,idx] : adj[i]) {
            int nxt = edge2bct[idx];
            bct[bct_num].adj.push_back(nxt);
            bct[nxt].adj.push_back(bct_num);
        }
    }

    num = 0;
    make_tree(1);

    for (int i=1; i<=24; i++) {
        for (int j=1; j<=bct_num; j++) {
            table[i][j] = table[i-1][table[i-1][j]];
        }
    }

    int Q; cin>>Q;

    auto query1 = [&](int a, int b, int c) {
        if (bct[c].isbridge == 0) return true;

        if (!(euler[c].first < euler[a].first && euler[a].second < euler[c].second)
        && !(euler[c].first < euler[b].first && euler[b].second < euler[c].second)) {
            return true;
        }

        if ((euler[c].first < euler[a].first && euler[a].second < euler[c].second) &&
        (euler[c].first < euler[b].first && euler[b].second < euler[c].second)) {
            return getlca(a,b) != c;
        }
        return false;
    };

    auto query2 = [&](int a, int b, int c) {
        if (bct[c].iscut == 0) return true;

        if (!(euler[c].first < euler[a].first && euler[a].second < euler[c].second)
        && !(euler[c].first < euler[b].first && euler[b].second < euler[c].second)) {
            return true;
        }

        if ((euler[c].first < euler[a].first && euler[a].second < euler[c].second) &&
        (euler[c].first < euler[b].first && euler[b].second < euler[c].second)) {
            return getlca(a,b) != c;
        }
        return false;
    };

    while (Q--) {
        int t; cin>>t;
        if (t == 1) {
            int a,b,g1,g2; cin>>a>>b>>g1>>g2;
            if (g1 > g2) swap(g1, g2);
            int idx = lower_bound(all(zip), pi(g1, g2)) - zip.begin();
            a = vtx2bct[a], b = vtx2bct[b];
            int c = edge2bct[idx];

            cout<<(query1(a,b,c) ? "yes" : "no")<<'\n';
        }
        else {
            int a,b,c; cin>>a>>b>>c;
            a = vtx2bct[a], b = vtx2bct[b], c = vtx2bct[c];

            cout<<(query2(a,b,c) ? "yes" : "no")<<'\n';
        }
    }


    return 0;
}