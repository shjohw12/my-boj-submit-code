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











struct fraction {
    __int128 ja;
    __int128 mo;

    fraction(__int128 ja = 0, __int128 mo = 1) {
        __int128 g = __gcd(ja, mo);
        ja /= g, mo /= g;
        if (mo < 0) {
            ja *= -1;
            mo *= -1;
        }
        this->ja = ja;
        this->mo = mo;
    }

    bool operator<(fraction O) {
        return ja * O.mo < mo *O.ja;
    }
    bool operator==(fraction O) {
        return ja * O.mo == mo * O.ja;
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






    int n; cin >> n;
    vector<tuple<int, int, int>> A(n);
    for (auto &[s, e, v] : A) {
        cin >> s >> e >> v;
    }

    int res = 0;

    for (int i = 0; i < n; i++) {
        auto [s, e, v] = A[i];
        int cnt = 1;

        vector<fraction> zip;
        vector<pair<fraction, fraction>> u;

        for (int j = 0; j < n; j++) {
            if (i == j) {
                continue;
            }

            auto [ss, ee, vv] = A[j];

            int V = vv - v;
            int S = ss - s;
            int E = ee - s;
            debug(V, S, E);

            // 양 끝 점 [S,E] 속도 V
            if (V == 0) {
                if (!(E < 0 || S > 0)) {
                    ++cnt;
                }
            }
            else if (V > 0) {
                if (S <= 0) {
                    fraction L = fraction(-E, V);
                    fraction R = fraction(-S, V);

                    if (E >= 0) {
                        L = fraction();
                    }

                    u.emplace_back(L, R);
                    zip.push_back(L);
                    zip.push_back(R);
                }
            }
            else {
                if (E >= 0) {
                    // if (i == 1 && j == 0) {
                    //     debug(S, V);
                    //     debug(E, V);
                    // }
                    fraction L = fraction(S, -V);
                    fraction R = fraction(E, -V);

                    if (S <= 0) {
                        L = fraction();
                    }

                    u.emplace_back(L, R);
                    zip.push_back(L);
                    zip.push_back(R);
                }
            }
        }

        if (sz(zip) == 0) {
            res = max(res, cnt);
            continue;
        }

        debug("HI");

        sort(all(zip));
        zip.erase(unique(all(zip)), zip.end());

        vector<int> imos(sz(zip));

        debug(sz(zip));

        for (auto [L, R] : u) {
            debug(int(L.ja), int(L.mo), int(R.ja), int(R.mo));

            int lidx = lower_bound(all(zip), L) - zip.begin();
            int ridx = lower_bound(all(zip), R) - zip.begin();
            debug(lidx, ridx);

            ++imos[lidx];
            if (ridx != sz(zip) - 1) {
                --imos[ridx + 1];
            }
        }

        for (int i = 1; i < sz(imos); i++) {
            imos[i] += imos[i - 1];
        }

        res = max(res, cnt + *max_element(all(imos)));

    }


    for (int i = 0; i < n; i++) {
        auto [s, e, v] = A[i];
        int cnt = 1;

        vector<fraction> zip;
        vector<pair<fraction, fraction>> u;

        for (int j = 0; j < n; j++) {
            if (i == j) {
                continue;
            }

            auto [ss, ee, vv] = A[j];

            int V = vv - v;
            int S = ss - e;
            int E = ee - e;
            debug(V, S, E);

            // 양 끝 점 [S,E] 속도 V
            if (V == 0) {
                if (!(E < 0 || S > 0)) {
                    ++cnt;
                }
            }
            else if (V > 0) {
                if (S <= 0) {
                    fraction L = fraction(-E, V);
                    fraction R = fraction(-S, V);

                    if (E >= 0) {
                        L = fraction();
                    }

                    u.emplace_back(L, R);
                    zip.push_back(L);
                    zip.push_back(R);
                }
            }
            else {
                if (E >= 0) {
                    fraction L = fraction(S, -V);
                    fraction R = fraction(E, -V);

                    if (S <= 0) {
                        L = fraction();
                    }

                    u.emplace_back(L, R);
                    zip.push_back(L);
                    zip.push_back(R);
                }
            }
        }

        if (sz(zip) == 0) {
            res = max(res, cnt);
            continue;
        }

        debug("HI");

        sort(all(zip));
        zip.erase(unique(all(zip)), zip.end());

        vector<int> imos(sz(zip));

        debug(sz(zip));

        for (auto [L, R] : u) {
            assert(L < R || L == R);
            int lidx = lower_bound(all(zip), L) - zip.begin();
            int ridx = lower_bound(all(zip), R) - zip.begin();
            debug(lidx, ridx);

            ++imos[lidx];
            if (ridx != sz(zip) - 1) {
                --imos[ridx + 1];
            }
        }

        for (int i = 1; i < sz(imos); i++) {
            imos[i] += imos[i - 1];
        }

        res = max(res, cnt + *max_element(all(imos)));
    }




    cout << res << '\n';


















    return 0;
}