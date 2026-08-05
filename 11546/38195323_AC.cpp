#include<bits/stdc++.h>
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










const int MAXN = 200200;



struct SEG {
    int st, en, le, ri, val, k;
    // vector<int> A, lazy;
    array<int, MAXN * 4> A, lazy;

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        this->st = st, this->en = en;

        // A.resize((en - st + 1) * 4 + 5);
        // lazy.resize((en - st + 1) * 4 + 5);

        fill(all(A), 0);
        fill(all(lazy), 0);
    }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        this->st = st, this->en = en;

        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            A[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;

        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == 0) {
            return;
        }

        A[nidx] = en - st + 1 - A[nidx];
        // A[nidx] += (en - st + 1) * lazy[nidx];
        // A[nidx] += lazy[nidx];
        // A[nidx] = lazy[nidx];

        if (st != en) {
            lazy[nidx << 1] ^= 1;
            lazy[nidx << 1 | 1] ^= 1;
            // lazy[nidx << 1] = lazy[nidx];
            // lazy[nidx << 1 | 1] = lazy[nidx];
        }

        lazy[nidx] = 0;
    }

    int solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    int solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return 0;
            // return inf;
            // return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        return solve(nidx << 1, st, mid) + solve(nidx << 1 | 1, mid + 1, en);
        // return min(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
        // return max(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int le, int ri) {
        this->le = le, this->ri = ri;
        _update(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            A[nidx] = en - st + 1 - A[nidx];
            // A[nidx] += (en - st + 1) * val;
            // A[nidx] += val;
            // A[nidx] = val;

            if (st != en) {
                lazy[nidx << 1] ^= 1;
                lazy[nidx << 1 | 1] ^= 1;
                // lazy[nidx << 1] = val;
                // lazy[nidx << 1 | 1] = val;
            }
            return;
        }

        int mid = (st + en) >> 1;

        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }

    // int find_kth(int k) {
    //     this->k = k;
    //     return find_kth(1, st, en);
    // }

    // int find_kth(int nidx, int st, int en) {
    //     prop(nidx, st, en);

    //     if (st == en) {
    //         return st;
    //     }

    //     int mid = (st + en) >> 1;
    //     prop(nidx << 1, st, mid);

    //     if (A[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid);
    //     }

    //     k -= A[nidx << 1];
    //     return find_kth(nidx << 1 | 1, mid + 1, en);
    // }
} seg;




struct BIT {
    int node_size, bias;
    // vector<int> A;
    array<int, MAXN> A;

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = 1 - st;

        // A.resize(node_size + 5);

        fill(all(A), 0);
    }

    // void init(int st, int en, auto origin) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = 1 - st;

    //     for (int i = 1, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i = 1; i <= node_size; i++) {
    //         int j = i + (i & -i);
    //         if (j <= node_size) {
    //             A[j] += A[i];
    //         }
    //     }
    // }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx -= idx & -idx) {
            ret ^= A[idx];
        }
        return ret;
    }

    void update(int idx) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] ^= 1;
        }
    }

    // int find_kth(int k) {
    //     int sum = 0, pos = 0;
    //     for (int i = __lg(node_size); i >= 0; i--) {
    //         int pos_nxt = pos | (1 << i);
    //         if (pos_nxt < node_size && sum + A[pos_nxt] < k) {
    //             pos = pos_nxt;
    //             sum += A[pos];
    //         }
    //     }
    //     return pos + 1 - bias;
    // }
} bit;




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    vector<int> zip;
    vector<tuple<int, int, int>> plant(n);
    for (int i = 0; i < n; i++) {
        auto &[x, y, idx] = plant[i];
        cin >> x >> y;
        idx = i + 1;
        zip.push_back(y);
    }

    vector<pi> wall(m);

    for (int i = 0; i < m; i++) {
        auto &[x, y] = wall[i];
        cin >> x >> y;
        zip.push_back(y);
        zip.push_back(y - 1);
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    sort(all(wall));
    sort(all(plant), greater<tuple<int, int, int>>());

    bit.init(0, sz(zip) - 1);


    int res = 0;

    for (int i = 0; i < m;) {
        // debug(i);
        while (sz(plant)) {
            // debug("HI");
            auto [x, y, idx] = plant.back();
            if (x < wall[i].first) {
                // debug("HI");

                y = lower_bound(all(zip), y) - zip.begin();
                // int ret = seg.solve(y, y);
                // debug(idx, ret);

                if (bit.solve(y) == 0) {
                    res += idx;
                }
                plant.pop_back();
            }
            else {
                break;
            }
        }

        int j = i;
        while (j < m && wall[j].first == wall[i].first) {
            ++j;
            // debug(j);
        }
        // debug(j);

        for (int it = i; it < j; it += 2) {
            int lo = wall[it].second;
            int hi = wall[it + 1].second;
            // debug(lo + 1, hi - 1);
            // debug(lo, hi);
            lo = lower_bound(all(zip), lo) - zip.begin();
            hi = lower_bound(all(zip), hi - 1) - zip.begin();
            bit.update(lo);
            if (hi != sz(zip) - 1) {
                bit.update(hi + 1);
            }
        }

        i = j;
    }

    while (sz(plant)) {
        auto [x, y, idx] = plant.back();
        y = lower_bound(all(zip), y) - zip.begin();
        if (bit.solve(y) == 0) {
            res += idx;
        }
        plant.pop_back();
    }


    cout << res << '\n';



















    return 0;
}