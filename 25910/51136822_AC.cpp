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








int par[100100];
vector<pair<int, int>> adj[100100];

int sub[100100][20][2];
int top[100100][20][2];


void getsub(int cur) {
    for (int i = 0; i < 20; i++) {
        sub[cur][i][0] = 1;
    }

    for (auto [nxt, w] : adj[cur]) {
        if (par[cur] == nxt) {
            continue;
        }
        par[nxt] = cur;
        getsub(nxt);
        for (int i = 0; i < 20; i++) {
            if (w >> i & 1) {
                sub[cur][i][0] += sub[nxt][i][1];
                sub[cur][i][1] += sub[nxt][i][0];
            }
            else {
                sub[cur][i][0] += sub[nxt][i][0];
                sub[cur][i][1] += sub[nxt][i][1];
            }
        }
    }
}

void gettop(int cur) {

    int allsum[20][2];

    for (int i = 0; i < 20; i++) {
        allsum[i][0] = top[cur][i][0];
        allsum[i][1] = top[cur][i][1];
    }

    for (auto [nxt, w] : adj[cur]) {
        if (par[cur] == nxt) {
            continue;
        }
        for (int i = 0; i < 20; i++) {
            if (w >> i & 1) {
                allsum[i][0] += sub[nxt][i][1];
                allsum[i][1] += sub[nxt][i][0];
            }
            else {
                allsum[i][0] += sub[nxt][i][0];
                allsum[i][1] += sub[nxt][i][1];
            }
        }
    }

    for (auto [nxt, w] : adj[cur]) {
        if (par[cur] == nxt) {
            continue;
        }
        for (int i = 0; i < 20; i++) {
            if (w >> i & 1) {
                top[nxt][i][0] += allsum[i][1] - sub[nxt][i][0];
                top[nxt][i][1] += allsum[i][0] - sub[nxt][i][1] + 1;
            }
            else {
                top[nxt][i][0] += allsum[i][0] - sub[nxt][i][0] + 1;
                top[nxt][i][1] += allsum[i][1] - sub[nxt][i][1];
            }

        }
    }
    for (auto [nxt, w] : adj[cur]) {
        if (par[cur] == nxt) {
            continue;
        }
        gettop(nxt);
    }

}












signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, X; cin >> n >> X;

    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }



    getsub(1);
    gettop(1);

    int res = inf;

    for (int i = 1; i <= n; i++) {
        int cur = 0;
        for (int j = 0; j < 20; j++) {
            if (X >> j & 1) {
                cur += sub[i][j][0];
                cur += top[i][j][0];
            }
            else {
                cur += sub[i][j][1];
                cur += top[i][j][1];
            }
        }
        res = min(res, cur);
    }


    cout << res << '\n';













    return 0;
}