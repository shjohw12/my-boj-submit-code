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















template<typename T>
struct Seg {
    int node_size, bias;
    T id;
    vector<T> node;

    T merge(T L, T R) {
        // return L + R;
        // return min(L, R);
        return max(L, R);
    }

    void init(int st, int en, T id) {
        node_size = en - st + 1;
        bias = -st;
        this->id = id;
        node.resize(2 * node_size);
        fill(all(node), id);
    }

    void init(int st, int en, auto origin, T id) {
        node_size = en - st + 1;
        bias = -st;
        this->id = id;
        node.resize(2 * node_size);
        for (int i = node_size, j = st; j <= en; i++, j++) {
            node[i] = origin[j];
        }
        for (int i = node_size - 1; i > 0; i--) {
            node[i] = merge(node[i << 1], node[i << 1 | 1]);
        }
    }

    T solve(int le, int ri) {
        T ret = id;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret = merge(ret, node[le]);
                ++le;
            }
            if (~ri & 1) {
                ret = merge(ret, node[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, T val) {
        idx += node_size + bias;
        node[idx] = val;
        // node[idx] = merge(node[idx], val);
        for (idx >>= 1; idx > 0; idx >>= 1) {
            node[idx] = merge(node[idx << 1], node[idx << 1 | 1]);
        }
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
    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    if (accumulate(all(A), 0LL) < m) {
        cout << -1 << '\n';
        return 0;
    }

    for (auto x : A) {
        if (x >= m) {
            cout << "Free!" << '\n';
            return 0;
        }
    }

    Seg<int> seg;

    int res = -1;

    for (int le = 0, ri = n - 2; le <= ri;) {
        int mid = (le + ri) / 2;
        seg.init(0, n - 1, minf);

        for (int i = 0; i < n; i++) {
            int j = i - (mid + 1);
            int mx = max(0LL, seg.solve(0, j));
            seg.update(i, mx + A[i]);
        }

        if (seg.solve(0, n - 1) >= m) {
            res = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }


    }




    assert(res != -1);


    cout << res << '\n';














    return 0;
}