#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream& os, C container) {
    bool flag = false;
    os << '[';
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int T, K; cin >> T >> K;

    vector<vector<int>> ski(5);
    for (int i = 0; i < 5; i++) {
        int l; cin >> l;
        ski[i].resize(l + 1);
        for (int j = 1; j <= l; j++) {
            cin >> ski[i][j];
        }
    }

    debug(ski);

    vector<vector<int>> won(3);
    vector<vector<array<int, 5>>> clo(3);

    for (int t = 0; t < 3; t++) {
        int M; cin >> M;
        won[t].resize(M + 1);
        clo[t].resize(M + 1);
        // cout << "HI" << endl;

        for (int i = 1; i <= M; i++) {
            cin >> won[t][i];
        }
        // cout << "HI11" << endl;


        clo[t][0] = { 0,0,0,0,0 };

        for (int i = 1; i <= M; i++) {
            for (auto& x : clo[t][i]) {
                cin >> x;
            }
        }
        // cout << "HI" << endl;
    }

    debug(won);
    debug(clo);

    int res = 0;
    // ++T;


    for (int i = 0; i < sz(won[0]); i++) {

        // if (won[0][i] > T) {
        //     continue;
        // }

        for (int j = 0; j < sz(won[1]); j++) {

            // if (won[0][i] + won[1][j] > T) {
            //     continue;
            // }


            for (int k = 0; k < sz(won[2]);k++) {

                if (won[0][i] + won[1][j] + won[2][k] > T) {
                    continue;
                }

                int used = won[0][i] + won[1][j] + won[2][k];

                int cur = 0;

                array<int, 5> o = { 0,0,0,0,0 };

                for (int t = 0; t < 5; t++) {
                    o[t] += clo[0][i][t] + clo[1][j][t] + clo[2][k][t];
                }

                for (int t = 0; t < 5; t++) {
                    cur += ski[t][min(o[t], sz(ski[t]) - 1)];
                }


                res = max(res, cur);


                if (used + K > T) {
                    continue;
                }

                if (i != 0) {
                    // 0 방어구 i번, 스킬 t 소모하여
                    for (int t = 0; t < 5; t++) {
                        if (clo[0][i][t] == 0) {
                            continue;
                        }
                        o[t]--;
                        // 스킬 tt 강화
                        for (int tt = 0; tt < 5; tt++) {
                            if (t == tt) {
                                continue;
                            }
                            o[tt]++;

                            cur = 0;

                            for (int ttt = 0; ttt < 5; ttt++) {
                                cur += ski[ttt][min(o[ttt], sz(ski[ttt]) - 1)];
                            }


                            res = max(res, cur);


                            o[tt]--;
                        }
                        o[t]++;
                    }

                }


                if (j != 0) {
                    // 1 방어구 j번, 스킬 t 소모하여
                    for (int t = 0; t < 5; t++) {
                        if (clo[1][j][t] == 0) {
                            continue;
                        }
                        o[t]--;
                        // 스킬 tt 강화
                        for (int tt = 0; tt < 5; tt++) {
                            if (t == tt) {
                                continue;
                            }
                            o[tt]++;

                            cur = 0;

                            for (int ttt = 0; ttt < 5; ttt++) {
                                cur += ski[ttt][min(o[ttt], sz(ski[ttt]) - 1)];
                            }

                            res = max(res, cur);

                            o[tt]--;
                        }
                        o[t]++;
                    }
                }



                if (k != 0) {
                    // 2 방어구 k번, 스킬 t 소모하여
                    for (int t = 0; t < 5; t++) {
                        if (clo[2][k][t] == 0) {
                            continue;
                        }
                        o[t]--;
                        // 스킬 tt 강화
                        for (int tt = 0; tt < 5; tt++) {
                            if (t == tt) {
                                continue;
                            }
                            o[tt]++;

                            cur = 0;

                            for (int ttt = 0; ttt < 5; ttt++) {
                                cur += ski[ttt][min(o[ttt], sz(ski[ttt]) - 1)];
                            }


                            res = max(res, cur);


                            o[tt]--;
                        }
                        o[t]++;
                    }
                }


            }







        }


    }







    cout << res << "\n";











    return 0;
}