#include<bits/stdc++.h>
// #define int ll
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


















bool prime[10010];
vector<int> adj[10010];

int id2p[10010];
int p2id[10010];

int dist[2020][2020];

signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int num = 0;

    for (int i = 1000; i < 10000; i++) {
        bool ok = true;
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                ok = false;
                break;
            }
        }
        prime[i] = ok;
        if (ok) {
            ++num;
            p2id[i] = num;
            id2p[num] = i;
        }
    }

    // debug(num);
    // return 0;



    for (int i = 1000; i < 10000; i++) {
        if (prime[i] == false) {
            continue;
        }
        string s = to_string(i);

        for (int j = 0; j < 4; j++) {
            for (char c = '0'; c <= '9'; c++) {
                if (s[j] != c) {
                    auto t = s;
                    t[j] = c;
                    int nxt = stoll(t);

                    if (prime[nxt]) {
                        adj[p2id[i]].push_back(p2id[nxt]);
                    }
                }
            }
        }
    }


    memset(dist, 0x3f, sizeof(dist));

    for (int x = 1; x <= num; x++) {
        vector<int> que(1, x);

        dist[x][x] = 0;

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            for (auto nxt : adj[cur]) {
                if (dist[x][nxt] > dist[x][cur] + 1) {
                    dist[x][nxt] = dist[x][cur] + 1;
                    que.push_back(nxt);
                }
            }
        }
    }





    int TC; cin >> TC;
    while (TC--) {
        int S, T; cin >> S >> T;

        S = p2id[S], T = p2id[T];

        int res = dist[S][T];

        if (res == inf) {
            cout << "Impossible" << '\n';
        }
        else {
            cout << res << '\n';
        }
    }




























    return 0;
}