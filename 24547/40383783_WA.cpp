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
struct Bit {
    int node_size, bias;
    T I;
    vector<T> node;

    T merge(T L, T R) {
        return L + R;
        // return min(L, R);
        // return max(L, R);
    }

    void init(int st, int en, T I) {
        node_size = en - st + 1;
        bias = 1 - st;
        this->I = I;
        node.resize(node_size + 1);
        fill(all(node), I);
    }

    void init(int st, int en, auto origin, T I) {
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

    vector<int> b(1010);

    Bit<int> bit;
    bit.init(1, 100'000, 0);

    Bit<int> bit2;
    bit2.init(1, 100'000, 0);

    vector<int> cnt(100100);


    for (int i = 0; i < n; i++) {
        cin >> a[i];
        bit.update(a[i], 1);
        bit2.update(a[i], a[i]);
        ++cnt[a[i]];
        for (int x = 1; x < 1010; x++) {
            b[x] += a[i] / x * x;
        }
    }



    int all = accumulate(all(a), 0LL);



    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        if (t == 1) {
            int x; cin >> x;

            int sub = 0;

            if (x < 1010) {
                sub = b[x];
            }
            else {

                for (int i = 1;; i++) {
                    // x*i ~ x*(i+1) - 1
                    int l = x * i;
                    int r = x * (i + 1) - 1;
                    r = min(r, 100'000LL);

                    if (l <= r) {
                        sub += (bit.solve(r) - bit.solve(l - 1)) * i * x;
                    }
                    else {
                        break;
                    }

                }

            }

            cout << all - sub << '\n';
        }
        else if (t == 2) {
            int x; cin >> x;

            int sub = 0;

            for (int i = 1; i < 1010; i++) {
                sub += x / i * i * cnt[i];
            }

            for (int i = 1;; i++) {
                int r = x / i;
                int l = (x + i) / (i + 1);

                l = max(l, 1010LL);

                if (l > r) {
                    break;
                }

                sub += (bit2.solve(r) - bit2.solve(l - 1)) * i;
            }

            cout << x * n - sub << '\n';



        }
        else if (t == 3) {
            int idx, x; cin >> idx >> x;
            --idx;

            bit.update(a[idx], -1);
            bit2.update(a[idx], -a[idx]);
            for (int x = 1; x < 1010; x++) {
                b[x] += a[idx] / x * x;
            }

            all -= a[idx];

            --cnt[a[idx]];




            a[idx] = x;
            bit.update(a[idx], 1);
            bit2.update(a[idx], a[idx]);
            for (int x = 1; x < 1010; x++) {
                b[x] += a[idx] / x * x;
            }

            all += a[idx];

            ++cnt[a[idx]];
        }
        else {
            throw;
        }





    }





















    return 0;
}