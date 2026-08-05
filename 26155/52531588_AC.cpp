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
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    // cout << fixed << setprecision(20);
 
 
 
 
 
 
 
    int n, m; scanf("%lld %lld", &n, &m);
    struct Edge {
        int u, v;
        int p;
        bool operator<(const Edge& O) const {
            return p > O.p;
        }
    };
 
    vector<Edge> edges(m);
    for (auto& edge : edges) {
        scanf("%lld %lld", &edge.u, &edge.v);
        int t, tt;
        scanf("%lld.%lld", &t, &tt);
        edge.p = t * 10000 + tt;
    }
 
    sort(all(edges));
 
    struct Query {
        int orgIdx;
        int pp;
        bool operator<(const Query& O) const {
            return pp > O.pp;
        }
    };
 
    int Q; scanf("%lld", &Q);
    vector<Query> queries(Q);
    for (int i = 0; i < Q; i++) {
        int t, tt;
        scanf("%lld.%lld", &t, &tt);
        queries[i].pp = t * 10000 + tt;
        queries[i].orgIdx = i;
    }
 
    sort(all(queries));
 
    int edgeIdx = -1;
 
    int res = n;
 
    vector<int> par(n, -1);
 
    function<int(int)> Find = [&](int x) {
        if (par[x] == -1) {
            return x;
        }
        par[x] = Find(par[x]);
        return par[x];
    };
 
    auto Union = [&](int x, int y)->bool {
        x = Find(x), y = Find(y);
        if (x != y) {
            par[x] = y;
            return true;
        }
        return false;
    };
 
    vector<int> ans(Q);
 
    for (auto q : queries) {
        while (edgeIdx + 1 < m && edges[edgeIdx + 1].p >= q.pp) {
            ++edgeIdx;
            auto& curEdge = edges[edgeIdx];
            bool r = Union(curEdge.u, curEdge.v);
            if (r) {
                --res;
            }
        }
 
        ans[q.orgIdx] = res;
    }
 
    for (auto x : ans) {
        printf("%lld\n", x);
    }
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
    return 0;
}
