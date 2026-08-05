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










int psum[400400];

int getsum(int l, int r) {
    return psum[r] - (l == 0 ? 0 : psum[l - 1]);
}



template<typename T>
struct Seg {
    int st, en, le, ri, idx, k;
    int val;
    T I;
    vector<T> node;

    // T merge(T L, T R) {
    //     return L + R;
    //     // return min(L, R);
    //     // return max(L, R);
    // }

    void init(int st, int en, T I) {
        this->st = st, this->en = en;
        this->I = I;
        node.resize((en - st + 1) * 4);
        fill(all(node), I);
    }

    // void init(int st, int en, auto origin, T I) {
    //     this->st = st, this->en = en;
    //     this->I = I;
    //     node.resize((en - st + 1) * 4);
    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         node[idx] = origin[st];
    //         return;
    //     }
    //     int mid = (st + en) >> 1;
    //     init(nidx << 1, st, mid, origin);
    //     init(nidx << 1 | 1, mid + 1, en, origin);
    //     node[idx] = merge(node[idx << 1], node[idx << 1 | 1]);
    // }

    // T solve(int le, int ri) {
    //     this->le = le, this->ri = ri;
    //     return solve(1, st, en);
    // }

    // T solve(int nidx, int st, int en) {
    //     if (st > ri || en < le || le > ri) {
    //         return I;
    //     }
    //     if (le <= st && en <= ri) {
    //         return node[nidx];
    //     }
    //     int mid = (st + en) >> 1;
    //     return merge(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    // }

    void update(int le, int ri, int val) {
        this->le = le, this->ri = ri;
        this->val = val;
        _update(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        debug(st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            node[nidx].second += val;

            if (node[nidx].second == 1) {
                node[nidx].first = getsum(st, en);
            }
            else if (node[nidx].second == 0) {
                node[nidx].first = 0;
                if (st != en) {
                    node[nidx].first = node[nidx << 1].first + node[nidx << 1 | 1].first;
                }
            }
            return;
        }
        int mid = (st + en) >> 1;
        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);
        if (node[nidx].second == 0) {
            node[nidx].first = 0;
            if (st != en) {
                node[nidx].first = node[nidx << 1].first + node[nidx << 1 | 1].first;
            }
        }
    }

    // int find_kth(int k) {
    //     this->k = k;
    //     return find_kth(1, st, en);
    // }

    // int find_kth(int nidx, int st, int en) {
    //     if (st == en) {
    //         return st;
    //     }
    //     int mid = (st + en) >> 1;
    //     if (node[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid);
    //     }
    //     k -= node[nidx << 1];
    //     return find_kth(nidx << 1 | 1, mid + 1, en);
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
    vector<int> zip;
    vector<tuple<int, int, int, int>> sweep(2 * n);
    for (int i = 0; i < n; i++) {
        int le, ri, lo, hi; cin >> le >> ri >> lo >> hi;
        zip.push_back(lo);
        zip.push_back(hi);
        sweep[2 * i] = tuple(le, lo, hi, 1);
        sweep[2 * i + 1] = tuple(ri, lo, hi, -1);
    }

    sort(all(sweep));

    int px = 0;

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    for (int i = 0; i < sz(zip) - 1; i++) {
        psum[i] = (i == 0 ? 0 : psum[i - 1]) + zip[i + 1] - zip[i];
    }

    Seg<pi> seg;
    seg.init(0, sz(zip) - 1, pi(0, 0));


    int res = 0;

    for (auto [x, lo, hi, val] : sweep) {

        debug(x, lo, hi, val);


        res += (x - px) * seg.node[1].first;


        int l = lower_bound(all(zip), lo) - zip.begin();
        int h = lower_bound(all(zip), hi) - zip.begin();

        seg.update(l, h - 1, val);

        debug(seg.node);

        debug(x - px, seg.node[1].first);




        px = x;
    }





    cout << res << '\n';

















    return 0;
}