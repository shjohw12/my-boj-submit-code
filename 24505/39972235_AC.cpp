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












const int mod = int(1e9) + 7;

template<typename T>
struct Bit {
    int node_size, bias;
    T I;
    vector<T> node;

    T merge(T L, T R) {
        T ret = L + R;
        if (ret >= mod) {
            ret -= mod;
        }
        return ret;
        // return min(L, R);
        // return max(L, R);
    }

    Bit(int st = -1, int en = -1, T I = 0) {
        assert(st <= en);
        node_size = en - st + 1;
        bias = 1 - st;
        this->I = I;
        node.resize(node_size + 1, I);
    }

    Bit(int st, int en, auto origin, T I) {
        assert(st <= en);
        node_size = en - st + 1;
        bias = 1 - st;
        this->I = I;
        node.resize(node_size + 1);
        for (int i = 1, j = st; j <= en; i++, j++) {
            node[i] = origin[j];
        }
        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                node[j] = merge(node[j], node[i]);
            }
        }
    }

    void init(int st, int en, T I) {
        assert(st <= en);
        node_size = en - st + 1;
        bias = 1 - st;
        this->I = I;
        node.resize(node_size + 1);
        fill(all(node), I);
    }

    void init(int st, int en, auto origin, T I) {
        assert(st <= en);
        node_size = en - st + 1;
        bias = 1 - st;
        this->I = I;
        node.resize(node_size + 1);
        for (int i = 1, j = st; j <= en; i++, j++) {
            node[i] = origin[j];
        }
        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                node[j] = merge(node[j], node[i]);
            }
        }
    }

    T solve(int idx) {
        T ret = I;
        for (idx += bias; idx > 0; idx -= idx & -idx) {
            ret = merge(ret, node[idx]);
        }
        return ret;
    }

    void update(int idx, T val) {
        for (idx += bias; idx <= node_size; idx += idx & -idx) {
            node[idx] = merge(node[idx], val);
        }
    }

    // int find_kth(int k) {
    //     int sum = 0, pos = 0;
    //     for (int i = __lg(node_size); i >= 0; i--) {
    //         int pos_nxt = pos | (1 << i);
    //         if (pos_nxt < node_size && sum + node[pos_nxt] < k) {
    //             pos = pos_nxt;
    //             sum += node[pos];
    //         }
    //     }
    //     return pos + 1 - bias;
    // }
};






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<Bit<int>> bit(11);
    for (int i = 0; i < 11; i++) {
        bit[i].init(1, n, 0);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 10; j >= 1; j--) {
            bit[j].update(a[i], bit[j - 1].solve(a[i] - 1));
        }
        bit[0].update(a[i], 1);
    }




    cout << bit[10].solve(n) << '\n';

















    return 0;
}