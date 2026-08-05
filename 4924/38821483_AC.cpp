// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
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











const int MAXN = 1001001;

struct MINSEG {
    int node_size, bias;
    // vector<int> A;
    array<int, MAXN * 2> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = -st;

    //     // A.resize(node_size * 2 + 5);
    //     fill(all(A), 0);
    //     // fill(all(A), inf);
    //     // fill(all(A), minf);
    // }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }
        for (int i = node_size - 1; i; i--) {
            // A[i] = A[i << 1] + A[i << 1 | 1];
            A[i] = min(A[i << 1], A[i << 1 | 1]);
            // A[i] = max(A[i << 1], A[i << 1 | 1]);
        }
    }

    int solve(int le, int ri) {
        // int ret = 0;
        int ret = inf;
        // int ret = minf;

        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                ret = min(ret, A[le]);
                // ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                ret = min(ret, A[ri]);
                // ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
} minseg;



struct MAXSEG {
    int node_size, bias;
    // vector<int> A;
    array<int, MAXN * 2> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = -st;

    //     // A.resize(node_size * 2 + 5);
    //     fill(all(A), 0);
    //     // fill(all(A), inf);
    //     // fill(all(A), minf);
    // }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }
        for (int i = node_size - 1; i; i--) {
            // A[i] = A[i << 1] + A[i << 1 | 1];
            // A[i] = min(A[i << 1], A[i << 1 | 1]);
            A[i] = max(A[i << 1], A[i << 1 | 1]);
        }
    }

    int solve(int le, int ri) {
        // int ret = 0;
        // int ret = inf;
        int ret = minf;

        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                // ret = min(ret, A[le]);
                ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                // ret = min(ret, A[ri]);
                ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
} maxseg;



int mindiv[1001001];
int P[1001001];
// signed mintable[20][1001001];
// signed maxtable[20][1001001];


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    for (int i = 2; i < 1001001; i += 2) {
        mindiv[i] = 2;
    }

    for (int i = 3; i < 1001001; i += 2) {
        if (mindiv[i]) {
            continue;
        }
        mindiv[i] = i;

        for (int j = i * i; j < 1001001; j += i * 2) {
            if (mindiv[j] == 0) {
                mindiv[j] = i;
            }
        }
    }

    P[1] = 0;

    for (int i = 2; i < 1001001; i++) {
        if (mindiv[i] == i) {
            P[i] = -1;
        }
        else {
            int x = i;
            while (x > 1) {
                x /= mindiv[x];
                ++P[i];
            }
        }
    }

    for (int i = 2; i < 1001001; i++) {
        P[i] += P[i - 1];
    }

    debug(P[20]);

    for (int i = 1; i < 1001001; i++) {
        P[i] -= i;
    }

    minseg.init(0, 1001001 - 1, P);
    maxseg.init(0, 1001001 - 1, P);

    // for (int i = 1; i < 20; i++) {
        // for (int j = 1; j < 1001001; j++) {
            // mintable[i][j] = mintable[i - 1][j];
            // maxtable[i][j] = maxtable[i - 1][j];
//
            // if (j + (1 << (i - 1)) < 1001001) {
                // mintable[i][j] = min(mintable[i][j], mintable[i - 1][j + (1 << (i - 1))]);
                // maxtable[i][j] = max(maxtable[i][j], maxtable[i - 1][j + (1 << (i - 1))]);
            // }
        // }
    // }


    // auto getmin = [&](int le, int ri) {
    //     int lg = __lg(ri - le + 1);
    //     return min(mintable[lg][le], mintable[lg][ri - (1 << lg) + 1]);
    // };


    // auto getmax = [&](int le, int ri) {
    //     int lg = __lg(ri - le + 1);
    //     return max(maxtable[lg][le], maxtable[lg][ri - (1 << lg) + 1]);
    // };



    for (int tc = 1;; tc++) {
        int l, r; cin >> l >> r;
        if (l == -1) {
            break;
        }
        cout << tc << ". ";

        if (r - l + 1 <= 20) {
            int res = minf;
            for (int i = l; i <= r; i++) {
                for (int j = i; j <= r; j++) {
                    res = max(res, P[j] - P[i - 1]);
                }
            }
            cout << res << '\n';
        }
        else {
            cout << maxseg.solve(l, r) - minseg.solve(l - 1, r - 1) << '\n';
        }
    }

























    return 0;
}