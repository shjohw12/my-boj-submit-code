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
pi cango[4 * 200200];
pi cango500[200200];
pi table_cango500[20][200200];
pi table[500][200200];


pi GET(int le, int ri) {
    int lg = __lg(ri - le + 1);

    pi LLL = table_cango500[lg][le];
    pi RRR = table_cango500[lg][ri - (1 << lg) + 1];

    return pi(min(LLL.first, RRR.first), max(LLL.second, RRR.second));
}


void make_tree(int nidx, int st, int en) {
    if (st == en) {
        cango[nidx] = pi(L[st], R[st]);
        return;
    }


    int mid = (st + en) / 2;
    make_tree(nidx * 2, st, mid);
    make_tree(nidx * 2 + 1, mid + 1, en);

    pi LLL = cango[nidx * 2];
    pi RRR = cango[nidx * 2 + 1];

    cango[nidx] = pi(min(LLL.first, RRR.first), max(LLL.second, RRR.second));
}



pi solve(int nidx, int st, int en, int le, int ri) {
    if (st > ri || en < le || le > ri) {
        return pi(inf, minf);
    }

    if (le <= st && en <= ri) {
        return cango[nidx];
    }

    int mid = (st + en) / 2;

    pi l = solve(nidx * 2, st, mid, le, ri);
    pi r = solve(nidx * 2 + 1, mid + 1, en, le, ri);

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
        table[0][i] = pi(i, i);
    }

    make_tree(1, 1, n);



    // i에서 500번 이동해서 도달할 수 있는
    for (int i = 1; i <= n; i++) {
        pi cur = pi(i, i);
        for (int tt = 1; tt <= 500; tt++) {
            cur = solve(1, 1, n, cur.first, cur.second);
            if (tt <= 4) {
                debug(i, cur);
            }
        }
        cango500[i] = cur;
        table_cango500[0][i] = cur;
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            table_cango500[i][j] = table_cango500[i - 1][j];
            if (j + (1 << (i - 1)) <= n) {
                pi fuck = table_cango500[i - 1][j + (1 << (i - 1))];
                table_cango500[i][j] = pi(min(table_cango500[i][j].first, fuck.first), max(table_cango500[i][j].second, fuck.second));
            }
        }
    }


    // table[i][j] = j 에서 500 * i 번 이동해서 도달할 수 있는 구간
    for (int i = 1; i < 500; i++) {
        for (int j = 1; j <= n; j++) {
            table[i][j] = GET(table[i - 1][j].first, table[i - 1][j].second);
            debug(i, j, table[i][j]);
        }
    }




    while (Q--) {
        int S, T; cin >> S >> T;
        if (S == T) {
            cout << 0 << '\n';
            continue;
        }
        if (table[499][S].first > T || table[499][S].second < T) {
            cout << -1 << '\n';
            continue;
        }


        int res = -1;
        pi cur = pi(-1, -1);

        for (int tt = 498; tt >= 0; tt--) {
            if (table[tt][S].first > T || table[tt][S].second < T) {
                cur = table[tt][S];
                res = tt * 500;
                break;
            }
        }

        assert(~res);

        while (1) {
            ++res;
            cur = solve(1, 1, n, cur.first, cur.second);
            if (cur.first <= T && T <= cur.second) {
                break;
            }
        }

        cout << res << '\n';
    }


















    return 0;
}