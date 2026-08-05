#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> v) {
    os << '(' << v.first << ' ' << v.second << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ' ' << get<4>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, vector<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, deque<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, list<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, stack<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, queue<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.front();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif








const int MAXN = 100100;

vector<int> adj[MAXN];
int par[MAXN], sub[MAXN], lv[MAXN];
int in[MAXN], inv[MAXN], top[MAXN], dep[MAXN];
int num = 0;

// i를 루트로 하는 서브트리
// in[i] ~ in[i] + sub[i] - 1

// i를 포함하는 체인의 꼭대기 정점부터 i까지
// in[top[i]] ~ in[i]

void getsub(int cur) {
    sub[cur] = 1;

    for (int i = 0; i < sz(adj[cur]); i++) {
        if (i == 0 && adj[cur][0] == par[cur]) {
            swap(adj[cur][0], adj[cur].back());
        }

        int nxt = adj[cur][i];

        if (nxt != par[cur]) {
            par[nxt] = cur;
            lv[nxt] = lv[cur] + 1;
            getsub(nxt);

            sub[cur] += sub[nxt];
            if (sub[nxt] > sub[adj[cur][0]]) {
                swap(adj[cur][i], adj[cur][0]);
            }
        }
    }
}

void hld(int cur) {
    ++num;
    in[cur] = num;
    inv[num] = cur;

    for (int i = 0; i < sz(adj[cur]); i++) {
        int nxt = adj[cur][i];

        if (nxt != par[cur]) {
            top[nxt] = i == 0 ? top[cur] : nxt;
            dep[nxt] = dep[cur] + (i != 0);
            hld(nxt);
        }
    }
}

int getlca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        a = par[top[a]];
    }
    return in[a] < in[b] ? a : b;
}


bool painted[MAXN];


struct Node {
    int mnlv, mxlv, val;
    Node(int mnlv = inf, int mxlv = minf, int val = inf) : mnlv(mnlv), mxlv(mxlv), val(val) {}
};


struct SEG {
    int st, en, le, ri, idx;
    vector<Node> A;

    void init(int st, int en) {
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        fill(all(A), Node());
    }

    // void init(int st, int en) {
    //     this->st = st, this->en = en;
    //     A.resize((en - st + 1) * 4 + 5);
    //     init(1, st, en, origin);
    // }

    void init(int nidx, int st, int en) {
        if (st == en) {
            int idx = inv[st];
            A[nidx] = painted[idx] ? Node(lv[idx], lv[idx], inf) : Node();
            return;
        }
        int mid = (st + en) >> 1;

        init(nidx << 1, st, mid);
        init(nidx << 1 | 1, mid + 1, en);

        Node ret = Node();
        ret.mnlv = min(A[nidx << 1].mnlv, A[nidx << 1 | 1].mnlv);
        ret.mxlv = max(A[nidx << 1].mxlv, A[nidx << 1 | 1].mxlv);
        ret.val = min(A[nidx << 1].val, A[nidx << 1 | 1].val);
        ret.val = min(ret.val, A[nidx << 1 | 1].mnlv - A[nidx << 1].mxlv);

        A[nidx] = ret;
    }

    Node solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    Node solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return Node();
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        Node ret = Node();
        Node L = solve(nidx << 1, st, mid);
        Node R = solve(nidx << 1 | 1, mid + 1, en);

        ret.mnlv = min(L.mnlv, R.mnlv);
        ret.mxlv = max(L.mxlv, R.mxlv);
        ret.val = min(L.val, R.val);
        ret.val = min(ret.val, R.mnlv - L.mxlv);

        return ret;
    }

    void update(int idx) {
        this->idx = idx;
        update(1, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            int idx = inv[st];
            A[nidx] = painted[idx] ? Node(lv[idx], lv[idx], inf) : Node();
            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            update(nidx << 1, st, mid);
        }
        else {
            update(nidx << 1 | 1, mid + 1, en);
        }

        Node ret = Node();
        ret.mnlv = min(A[nidx << 1].mnlv, A[nidx << 1 | 1].mnlv);
        ret.mxlv = max(A[nidx << 1].mxlv, A[nidx << 1 | 1].mxlv);
        ret.val = min(A[nidx << 1].val, A[nidx << 1 | 1].val);
        ret.val = min(ret.val, A[nidx << 1 | 1].mnlv - A[nidx << 1].mxlv);

        A[nidx] = ret;
    }
};






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n, Q; cin >> n >> Q;
    vector<int> C(n + 5);

    using t3 = tuple<int, int, int>;
    vector<vector<t3>> query(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> C[i];
        query[C[i]].emplace_back(-1, i, 0);
    }

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int q = 0;

    for (int i = 0; i < Q; i++) {
        char t; cin >> t;
        if (t == 'U') {
            int a, c; cin >> a >> c;
            // a의 색이 c로 바뀜
            query[C[a]].emplace_back(-1, a, 0);
            C[a] = c;
            query[C[a]].emplace_back(-1, a, 0);
        }
        else if (t == 'Q') {
            ++q;
            int a, b, c; cin >> a >> b >> c;
            query[c].emplace_back(a, b, i);
        }
        else {
            throw;
        }
    }

    getsub(1);
    hld(1);

    vector<int> res(Q, -2);

    SEG tree;
    tree.init(1, n);


    auto solve = [&](int D, int U)->Node {

        vector<Node> v;

        while (1) {
            // 같은 체인
            if (top[D] == top[U]) {
                v.push_back(tree.solve(in[U], in[D]));
                break;
            }
            else {
                v.push_back(tree.solve(in[top[D]], in[D]));
                D = par[top[D]];
            }
        }

        reverse(all(v));

        while (sz(v) >= 2) {
            Node L = v[sz(v) - 2];
            Node R = v.back();

            Node ret = Node();
            ret.mnlv = min(L.mnlv, R.mnlv);
            ret.mxlv = max(L.mxlv, R.mxlv);
            ret.val = min(L.val, R.val);
            ret.val = min(ret.val, R.mnlv - L.mxlv);

            v.pop_back();
            v.back() = ret;
        }

        return v[0];
    };

    for (int color = 1; color <= n; color++) {
        for (auto [a, b, x] : query[color]) {
            // b 추가/제거
            if (a == -1) {
                painted[b] ^= true;
                tree.update(in[b]);
            }
            // a-b 경로 상에 있는
            else {
                if (lv[a] < lv[b]) {
                    swap(a, b);
                }

                int lca = getlca(a, b);

                // a-b 경로
                if (lca == b) {
                    Node ret = solve(a, b);
                    res[x] = ret.val;
                    if (res[x] > n) {
                        res[x] = -1;
                    }
                }
                // a-LCA 경로, b-(nxtlca) 경로
                else {
                    int nxtlca = -1;
                    for (auto nxt : adj[lca]) {
                        if (nxt == par[lca]) {
                            continue;
                        }
                        if (in[nxt] <= in[b] && in[b] <= in[nxt] + sub[nxt] - 1) {
                            nxtlca = nxt;
                        }
                    }

                    Node L = solve(a, lca);
                    Node R = solve(b, nxtlca);
                    res[x] = min(L.val, R.val);
                    res[x] = min(res[x], L.mnlv + R.mnlv - 2 * lv[lca]);
                    if (res[x] > n) {
                        res[x] = -1;
                    }
                }

            }
        }

        for (auto [a, b, x] : query[color]) {
            if (a == -1) {
                if (painted[b]) {
                    painted[b] = false;
                    tree.update(in[b]);
                }
            }
        }
    }



    for (int i = 0; i < Q; i++) {
        if (res[i] != -2) {
            cout << res[i] << '\n';
        }
    }

















    return 0;
}