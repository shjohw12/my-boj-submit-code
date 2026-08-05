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
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << "(", t) << ")";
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














struct Line {
    // i < j, dx >= 0
    int i, j, dx, dy;

    Line(int i, int j, pi p, pi q) : i(i), j(j), dx(q.first - p.first), dy(q.second - p.second) {}

    bool operator<(Line O) const {
        int L = dy * O.dx;
        int R = dx * O.dy;
        return tuple(L, i, j) < tuple(R, O.i, O.j);
    }

    bool operator==(Line O) const {
        return dy * O.dx == dx * O.dy;
    }
};

int det(pi A, pi B) {
    return A.first * B.second - A.second * B.first;
}

int getarea(pi A, pi B, pi C) {
    pi p = pi(B.first - A.first, B.second - A.second);
    pi q = pi(C.first - A.first, C.second - A.second);
    return abs(det(p, q));
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    while (1) {
        int n; cin >> n;

        if (n == 0) {
            break;
        }
        vector<pi> A(n);
        vector<int> pos(n);

        for (int i = 0; i < n; i++) {
            cin >> A[i].first >> A[i].second;
        }

        sort(all(A));
        iota(all(pos), 0);

        vector<Line> lines;
        lines.reserve(n * n);

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                lines.emplace_back(i, j, A[i], A[j]);
            }
        }

        sort(all(lines));

        int mn = inf;
        int mx = minf;

        for (int i = 0; i < sz(lines);) {
            int j = i;
            while (j + 1 < sz(lines) && lines[i] == lines[j + 1]) {
                ++j;
            }

            for (int k = i; k <= j; k++) {
                int u = lines[k].i;
                int v = lines[k].j;

                swap(pos[u], pos[v]);
                swap(A[pos[u]], A[pos[v]]);

                if (pos[v] < pos[u]) {
                    swap(u, v);
                }

                if (pos[u] > 0) {
                    mn = min(mn, getarea(A[pos[u]], A[pos[v]], A[pos[u] - 1]));
                    mx = max(mx, getarea(A[pos[u]], A[pos[v]], A[0]));
                }
                if (pos[v] < n - 1) {
                    mn = min(mn, getarea(A[pos[u]], A[pos[v]], A[pos[v] + 1]));
                    mx = max(mx, getarea(A[pos[u]], A[pos[v]], A[n - 1]));
                }
            }



            i = j + 1;
        }


        cout << mn / 2 << '.' << mn % 2 * 5 << ' ';
        cout << mx / 2 << '.' << mx % 2 * 5 << '\n';

    }
















    return 0;
}