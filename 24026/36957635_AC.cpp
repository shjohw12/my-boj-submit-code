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
ostream &operator<<(ostream &os, pair<auto, auto> v) {
    os << '(' << v.first << ' ' << v.second << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ' ' << get<4>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, vector<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, deque<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, list<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, stack<auto> v) {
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
ostream &operator<<(ostream &os, queue<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.front();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto> v) {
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









int L[200200];
int R[200200];
int leaf[200200];
pi seg[4 * 200200];
pi cango[4 * 200200];
pi table[20][4 * 200200];

int mx = 0;


void make_tree(int nidx, int st, int en) {
    mx = max(mx, nidx);
    seg[nidx] = pi(st, en);
    if (st == en) {
        leaf[st] = nidx;
        cango[nidx] = pi(L[st], R[st]);
        table[0][nidx] = cango[nidx];
        debug(nidx, st, en, cango[nidx]);
        return;
    }


    int mid = (st + en) / 2;
    make_tree(nidx * 2, st, mid);
    make_tree(nidx * 2 + 1, mid + 1, en);

    pi l = cango[nidx * 2];
    pi r = cango[nidx * 2 + 1];

    cango[nidx] = pi(min(l.first, r.first), max(l.second, r.second));
    table[0][nidx] = cango[nidx];

    debug(nidx, st, en, cango[nidx]);
}



pi solve(int nidx, int st, int en, int le, int ri, int lg) {
    if (st > ri || en < le || le > ri) {
        return pi(inf, minf);
    }

    if (le <= st && en <= ri) {
        return table[lg][nidx];
    }


    int mid = (st + en) / 2;

    pi l = solve(nidx * 2, st, mid, le, ri, lg);
    pi r = solve(nidx * 2 + 1, mid + 1, en, le, ri, lg);

    return pi(min(l.first, r.first), max(l.second, r.second));
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n, Q; cin >> n >> Q;

    for (int i = 1; i <= n; i++) {
        cin >> L[i] >> R[i];
    }


    make_tree(1, 1, n);

    for (int j = 1; j <= mx; j++) {
        debug(0, j, table[0][j]);
    }

    // node[j] 구간에서 2^i 번 이동해서 도달할 수 있는 구간
    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= mx; j++) {
            table[i][j] = solve(1, 1, n, table[i - 1][j].first, table[i - 1][j].second, i - 1);
            debug(i, j, table[i][j]);
        }
    }



    while (Q--) {
        int S, T; cin >> S >> T;
        if (S == T) {
            cout << 0 << '\n';
            continue;
        }

        if (table[19][leaf[S]].first > T || table[19][leaf[S]].second < T) {
            cout << -1 << '\n';
            continue;
        }

        pi cur = pi(S, S);

        int res = 0;

        for (int i = 19; i >= 0; i--) {
            pi ret = solve(1, 1, n, cur.first, cur.second, i);
            if (ret.first > T || ret.second < T) {
                res += 1 << i;
                cur = ret;
            }
        }


        cout << res + 1 << '\n';
    }















    return 0;
}