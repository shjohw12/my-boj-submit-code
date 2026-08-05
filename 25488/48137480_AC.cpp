#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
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
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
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

















vector<int> adj[200200];
vector<int> rev[200200];
bool vis[200200];

vector<int> post;

void getpost(int cur) {
    vis[cur] = true;
    for (auto nxt : rev[cur]) {
        if (vis[nxt] == false) {
            getpost(nxt);
        }
    }

    post.push_back(cur);
}


vector<int> scc[200200];
int sccinv[200200];
int sccnum = 0;

void getscc(int cur) {
    vis[cur] = false;
    scc[sccnum].push_back(cur);
    sccinv[cur] = sccnum;
    for (auto nxt : adj[cur]) {
        if (vis[nxt] == true) {
            getscc(nxt);
        }
    }
}

int red[200200];
int blue[200200];



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n, m; cin >> n >> m;
    while (m--) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        rev[b].push_back(a);
    }


    for (int i = 1; i <= n; i++) {
        if (vis[i] == false) {
            getpost(i);
        }
    }

    reverse(all(post));

    for (auto x : post) {
        if (vis[x] == true) {
            ++sccnum;
            getscc(x);
        }
    }




    int P; cin >> P;
    for (int i = 0; i < P; i++) {
        int a; cin >> a;
        red[sccinv[a]]++;
    }

    for (int i = 0; i < P; i++) {
        int a; cin >> a;
        blue[sccinv[a]]++;
    }

    bool ok = true;

    for (int i = 1; i <= sccnum; i++) {
        if (blue[i] != red[i]) {
            ok = false;
            break;
        }
    }



    cout << (ok ? "YES" : "NO") << '\n';































    return 0;
}