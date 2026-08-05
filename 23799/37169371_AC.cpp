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













const int MAXN = 200200;


int n;

vector<pi> adj[MAXN];
int par[MAXN], sub[MAXN], lv[MAXN];
int parw[MAXN];
int in[MAXN], inv[MAXN], top[MAXN], dep[MAXN];
int num = 0;

// i를 루트로 하는 서브트리
// in[i] ~ in[i] + sub[i] - 1

// i를 포함하는 체인의 꼭대기 정점부터 i까지
// in[top[i]] ~ in[i]

void getsub(int cur) {
    sub[cur] = 1;

    for (int i = 0; i < sz(adj[cur]); i++) {
        if (i == 0 && adj[cur][0].first == par[cur]) {
            swap(adj[cur][0], adj[cur].back());
        }

        auto [nxt, w] = adj[cur][i];

        if (nxt != par[cur]) {
            par[nxt] = cur;
            parw[nxt] = w;
            lv[nxt] = lv[cur] + 1;
            getsub(nxt);

            sub[cur] += sub[nxt];
            if (sub[nxt] > sub[adj[cur][0].first]) {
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
        auto [nxt, w] = adj[cur][i];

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



bool leaf[MAXN];
int W[200200];
int S[200200];

int leafcnt = 0;


struct SEG {
    int st, en, le, ri, idx, val, k;
    vector<int> A, lazy;

    void init(int st, int en) {
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        lazy.resize((en - st + 1) * 4 + 5);
        fill(all(A), 0);
        fill(all(lazy), 0);
    }

    // void init(int st, int en, auto origin) {
    //     this->st = st, this->en = en;
    //     A.resize((en - st + 1) * 4 + 5);
    //     lazy.resize((en - st + 1) * 4 + 5);

    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx] = origin[st];
    //         return;
    //     }
    //     int mid = (st + en) >> 1;

    //     init(nidx << 1, st, mid, origin);
    //     init(nidx << 1 | 1, mid + 1, en, origin);

    //     A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
    //     // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
    //     // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    // }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == 0) {
            return;
        }

        A[nidx] = S[en] - S[st - 1] - A[nidx];

        // A[nidx] += (en - st + 1) * lazy[nidx];
        // A[nidx] += lazy[nidx];
        // A[nidx] = lazy[nidx];

        if (st != en) {
            lazy[nidx << 1] ^= 1;
            lazy[nidx << 1 | 1] ^= 1;
            // lazy[nidx << 1] = lazy[nidx];
            // lazy[nidx << 1 | 1] = lazy[nidx];
        }

        lazy[nidx] = 0;
    }

    int solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    int solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return 0;
            // return inf;
            // return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        return solve(nidx << 1, st, mid) + solve(nidx << 1 | 1, mid + 1, en);
        // return min(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
        // return max(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int le, int ri) {
        this->le = le, this->ri = ri;
        _update(1, st, en);
    }

    void update2(int idx, int val) {
        this->idx = idx, this->val = val;
        _update2(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            A[nidx] = S[en] - S[st - 1] - A[nidx];
            // A[nidx] += val;
            // A[nidx] = val;

            if (st != en) {
                lazy[nidx << 1] ^= 1;
                lazy[nidx << 1 | 1] ^= 1;
                // lazy[nidx << 1] = val;
                // lazy[nidx << 1 | 1] = val;
            }
            return;
        }

        int mid = (st + en) >> 1;

        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }

    void _update2(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st == en) {
            A[nidx] = val;
            return;
        }

        int mid = (st + en) >> 1;

        if (idx <= mid) {
            _update2(nidx << 1, st, mid);
        }
        else {
            _update2(nidx << 1 | 1, mid + 1, en);
        }

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
    }
} tree;




int init(int cur) {
    leaf[cur] = true;
    int ret = 0;
    for (auto [nxt, w] : adj[cur]) {
        if (nxt > n) {
            continue;
        }
        if (nxt != par[cur]) {
            leaf[cur] = false;
            ret += init(nxt);
        }
    }


    if (leaf[cur] || (ret & 1)) {
        tree.update2(in[cur], parw[cur]);
    }
    if (leaf[cur]) {
        ++leafcnt;
    }

    return leaf[cur] ? 1 : ret;
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    cin >> n;


    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    int root = -1;

    for (int i = 1; i <= n; i++) {
        if (sz(adj[i]) >= 2) {
            root = i;
            break;
        }
    }

    assert(~root);

    int Q; cin >> Q;

    vector<pi> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[x, w] = query[i];
        cin >> x >> w;

        adj[x].emplace_back(n + 1 + i, w);
        adj[n + 1 + i].emplace_back(x, w);
    }

    getsub(root);
    hld(root);

    for (int i = 1; i <= num; i++) {
        W[i] = parw[inv[i]];
        S[i] = S[i - 1] + W[i];
    }

    tree.init(1, num);

    init(root);

    debug(root);

    debug(tree.solve(1, num));


    for (int i = 0; i < Q; i++) {
        auto [x, w] = query[i];

        // n+1+i가 추가됨

        if (leaf[x]) {
            leaf[x] = false;
        }
        else {
            ++leafcnt;
            // x부터 뒤집힘
            for (int j = x; j; j = par[top[j]]) {
                tree.update(in[top[j]], in[j]);
            }
        }


        leaf[n + 1 + i] = true;
        tree.update2(in[n + 1 + i], w);

        debug(tree.solve(1, num));


        if (leafcnt & 1) {
            cout << -1 << '\n';
        }
        else {
            cout << tree.solve(1, num) << '\n';
        }
    }
























    return 0;
}