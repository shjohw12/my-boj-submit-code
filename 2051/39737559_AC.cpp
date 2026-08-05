// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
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















struct MATCH {
    int n, m;
    vector<int> A, B, lv, work;
    vector<vector<int>> adj;
    vector<int> que;
    vector<int> altA, altB;

    MATCH(int n, int m) : n(n), m(m), A(n + 5), B(m + 5), lv(n + 5), work(n + 5), adj(n + 5) {}

    void addedge(int st, int en) {
        adj[st].push_back(en);
    }

    bool bfs() {
        fill(all(lv), -1);
        que.clear();
        for (int i = 0; i < n; i++) {
            if (A[i] == -1) {
                lv[i] = 0;
                que.push_back(i);
            }
        }
        bool ret = false;
        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            for (auto nxt : adj[cur]) {
                if (B[nxt] == -1) {
                    ret = true;
                }
                else if (lv[B[nxt]] == -1) {
                    lv[B[nxt]] = lv[cur] + 1;
                    que.push_back(B[nxt]);
                }
            }
        }
        return ret;
    }

    bool dfs(int cur) {
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            int nxt = adj[cur][i];
            if (B[nxt] == -1 || (lv[B[nxt]] == lv[cur] + 1 && dfs(B[nxt]))) {
                A[cur] = nxt;
                B[nxt] = cur;
                return true;
            }
        }
        return false;
    }

    int solve() {
        int ret = 0;
        fill(all(A), -1);
        fill(all(B), -1);
        while (bfs()) {
            fill(all(work), 0);
            for (int i = 0; i < n; i++) {
                if (A[i] == -1 && dfs(i)) {
                    ++ret;
                }
            }
        }
        return ret;
    }


    void altpath(int cur) {
        if (altA[cur]) {
            return;
        }
        altA[cur] = 1;
        for (auto nxt : adj[cur]) {
            if (A[cur] != nxt && B[nxt] != -1) {
                altB[nxt] = 1;
                altpath(B[nxt]);
            }
        }
    }

    void find_cover() {
        altA.resize(n + 5);
        altB.resize(m + 5);
        for (int i = 0; i < n; i++) {
            if (A[i] == -1) {
                altpath(i);
            }
        }
    }

    bool is_coverA(int x) {
        return !altA[x];
    }

    bool is_coverB(int x) {
        return altB[x];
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






    int n, m; cin >> n >> m;

    MATCH match(n, m);

    for (int i = 0; i < n; i++) {
        int k; cin >> k;
        while (k--) {
            int j; cin >> j;
            --j;
            match.addedge(i, j);
        }
    }

    cout << match.solve() << '\n';
    match.find_cover();

    vector<int> A, B;

    for (int i = 0; i < n; i++) {
        if (match.is_coverA(i)) {
            A.push_back(i + 1);
        }
    }

    for (int i = 0; i < m; i++) {
        if (match.is_coverB(i)) {
            B.push_back(i + 1);
        }
    }

    cout << sz(A) << ' ';
    for (auto x : A) {
        cout << x << ' ';
    }
    cout << '\n';

    cout << sz(B) << ' ';
    for (auto x : B) {
        cout << x << ' ';
    }
    cout << '\n';
























    return 0;
}