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


















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n, m; cin >> n >> m;
    vector<int> a(n + 5);
    for (int i = 1; i <= n - 1; i++) {
        cin >> a[i];
    }

    int sum = accumulate(all(a), 0LL);

    vector<int> v(m);
    vector<int> cnt(n + 5);
    for (int i = 0; i < m; i++) {
        cin >> v[i];
        ++cnt[v[i]];
    }


    // 1부터 시작 ->

    int rep = m / (2 * n - 2);

    int left = m % (2 * n - 2);


    vector<int> curcnt(n + 5, 2 * rep);
    curcnt[1] = curcnt[n] = rep;


    // rep번 왕복

    int cur = rep * 2 * sum;
    int last = -1;
    bool right = false;
    if (left == 0) {
        cur -= a[0];
        last = 2;
    }
    else {
        --left;
        ++curcnt[1];

        right = true;
        last = 1;

        for (int i = 2; left > 0; left--) {
            ++curcnt[i];
            last = i;

            if (right) {
                cur += a[i - 1];
            }
            else {
                cur += a[i];
            }

            if (i == n) {
                right = false;
            }

            if (right) {
                ++i;
            }
            else {
                --i;
            }
        }
    }


    int cntzero = 0;
    for (int i = 1; i <= n; i++) {
        if (curcnt[i] == cnt[i]) {
            ++cntzero;
        }
    }

    debug(cnt);

    debug(last, right);


    int res = inf;



    // i에서 시작, last에서 끝남
    for (int i = 1; i <= n; i++) {

        if (i != 1) {
            cur -= a[i - 1];

            if (curcnt[i - 1] == cnt[i - 1]) {
                --cntzero;
            }

            --curcnt[i - 1];

            if (curcnt[i - 1] == cnt[i - 1]) {
                ++cntzero;
            }


            if (last == 1) {
                right = true;
            }
            if (last == n) {
                right = false;
            }

            if (right) {
                if (curcnt[last + 1] == cnt[last + 1]) {
                    --cntzero;
                }

                cur += a[last];

                ++curcnt[last + 1];
                if (curcnt[last + 1] == cnt[last + 1]) {
                    ++cntzero;
                }


                ++last;
            }
            else {
                if (curcnt[last - 1] == cnt[last - 1]) {
                    --cntzero;
                }

                cur += a[last - 1];
                ++curcnt[last - 1];

                if (curcnt[last - 1] == cnt[last - 1]) {
                    ++cntzero;
                }


                --last;
            }
        }

        debug(curcnt, cntzero);

        if (cntzero == n) {
            res = min(res, cur);
        }
    }


    left = m % (2 * n - 2);

    fill(all(curcnt), 2 * rep);
    curcnt[1] = curcnt[n] = rep;

    cur = rep * 2 * sum;
    last = -1;
    right = true;
    if (left == 0) {
        cur -= a[n - 1];
        last = n - 1;
    }
    else {
        --left;
        ++curcnt[n];

        right = false;
        last = n;

        for (int i = n - 1; left > 0; left--) {
            ++curcnt[i];
            last = i;

            if (right) {
                cur += a[i - 1];
            }
            else {
                cur += a[i];
            }

            if (i == 1) {
                right = true;
            }

            if (right) {
                ++i;
            }
            else {
                --i;
            }
        }
    }

    cntzero = 0;
    for (int i = 1; i <= n; i++) {
        if (curcnt[i] == cnt[i]) {
            ++cntzero;
        }
    }

    // i에서 시작, last에서 끝남
    for (int i = n; i >= 1; i--) {
        debug(i, last);
        if (i != n) {
            cur -= a[i];

            if (curcnt[i + 1] == cnt[i + 1]) {
                --cntzero;
            }

            --curcnt[i + 1];

            if (curcnt[i + 1] == cnt[i + 1]) {
                ++cntzero;
            }

            if (last == 1) {
                right = true;
            }
            if (last == n) {
                right = false;
            }

            if (right) {
                if (curcnt[last + 1] == cnt[last + 1]) {
                    --cntzero;
                }

                cur += a[last];

                ++curcnt[last + 1];
                if (curcnt[last + 1] == cnt[last + 1]) {
                    ++cntzero;
                }


                ++last;
            }
            else {
                if (curcnt[last - 1] == cnt[last - 1]) {
                    --cntzero;
                }

                cur += a[last - 1];
                ++curcnt[last - 1];

                if (curcnt[last - 1] == cnt[last - 1]) {
                    ++cntzero;
                }


                --last;
            }
        }

        if (cntzero == n) {
            res = min(res, cur);
        }
    }




    if (res == inf) {
        cout << "F" << '\n';
    }
    else {
        cout << res << '\n';
    }






    return 0;
}