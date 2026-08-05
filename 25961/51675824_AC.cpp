#include<bits/stdc++.h>
/* ordered_set */
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>

#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p) {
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
template<typename T1, typename T2, typename T3>
ostream &operator<<(ostream &os, priority_queue<T1, T2, T3> v) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







using namespace __gnu_pbds;

template<typename T, typename U = less<T>>
using ordered_set = tree<T, null_type, U, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) = The number of items in a set that are strictly smaller than k
// find_by_order(k) = It returns an iterator to the k-th(0-based) element





using Node = pair<int, int>;

Node info[500500];




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n, S; cin >> n >> S;
    int Q; cin >> Q;

    ordered_set<Node, greater<Node>> se;

    for (int i = 1; i <= n; i++) {
        se.insert(info[i] = Node(0, i));
    }



    for (int q = 0; q < Q; q++) {
        int x; cin >> x;

        se.erase(info[x]);
        info[x] = Node(info[x].first + 1, -q);
        se.insert(info[x]);

        cout << se.order_of_key(info[1]) + 1 << ' ';

        auto it = se.find_by_order(S - 1);

        int s_solved = it->first;
        int s_time = it->second;

        if (info[1].first < s_solved) {
            cout << s_solved - info[1].first + 1;
        }
        else if (info[1].first == s_solved) {
            if (info[1].second < s_time) {
                cout << 1;
            }
            else {
                cout << 0;
            }
        }
        else {
            cout << 0;
        }
        cout << '\n';

    }
























    return 0;
}