#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream& os, C container) {
    bool flag = false;
    os << '[';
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);
 
 
 
 
 
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n);
    vector<vector<int>> rev(n);
    while (m--) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        rev[b].push_back(a);
    }
 
    vector<char> vis(n);
 
    vector<int> post;
 
    function<void(int)> getpost = [&](int cur) {
        vis[cur] = true;
        for (auto nxt : rev[cur]) {
            if (vis[nxt] == false) {
                getpost(nxt);
            }
        }
 
        post.push_back(cur);
    };
 
 
    for (int i = 0; i < n; i++) {
        if (vis[i] == false) {
            getpost(i);
        }
    }
 
    reverse(all(post));
 
 
    vector<vector<int>> scc;
    vector<int> sccinv(n, -1);
 
    int sccn = 0;
    // 0 ~ sccn - 1
 
    function<void(int)> getscc = [&](int cur) {
        vis[cur] = false;
        scc[sccn].push_back(cur);
        sccinv[cur] = sccn;
        for (auto nxt : adj[cur]) {
            if (vis[nxt] == true) {
                getscc(nxt);
            }
        }
    };
 
    for (int i = 0; i < n; i++) {
        if (vis[post[i]] == true) {
            scc.push_back(vector<int>());
            getscc(post[i]);
            ++sccn;
        }
    }
 
    for (int i = sccn - 1; i > 0; i--) {
        bool ok = false;
 
        for (auto cur : scc[i]) {
            for (auto nxt : adj[cur]) {
                int t = sccinv[nxt];
                if (t == i - 1) {
                    ok = true;
                    break;
                }
            }
            if (ok == true) {
                break;
            }
        }
 
        if (ok == false) {
            cout << 0 << '\n';
            return 0;
        }
    }
 
 
    sort(all(scc[sccn - 1]));
 
    cout << sz(scc[sccn - 1]) << '\n';
    for (auto x : scc[sccn - 1]) {
        cout << x + 1 << ' ';
    }
 
 
    cout << '\n';
 
 
 
 
 
 
 
 
 
 
 
 
    return 0;
}
