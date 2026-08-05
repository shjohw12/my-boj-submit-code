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













const int MAXN = 100100 * 30;
const int MAXC = 2;


// MAXN = 문자열 개수 * 문자열 크기
// MAXC = 문자 개수

int K;
int res = 0;


struct TRIE {
    int chd[MAXN][MAXC];
    int sub[MAXN];
    int size = 1;

    void add(int x) {
        int cur = 0;
        for (int i = 29; i >= 0; i--) {
            int nxt = !!(x >> i & 1);
            if (chd[cur][nxt] == 0) {
                chd[cur][nxt] = size++;
            }
            cur = chd[cur][nxt];
            ++sub[cur];
        }
    }

    void solve(int x) {
        int cur = 0;
        for (int i = 29; i >= 0; i--) {
            int b = !!(K >> i & 1);

            debug(cur);

            // 반대쪽으로 가면 X
            if (b == 0) {
                int nxt = !!(x >> i & 1);
                cur = chd[cur][nxt];
                if (cur == 0) {
                    break;
                }
            }
            // 반대쪽으로 가면 O
            else {
                int nxt = !!(x >> i & 1);
                res += sub[chd[cur][nxt]];
                nxt = !(x >> i & 1);
                cur = chd[cur][nxt];
                if (cur == 0) {
                    break;
                }
            }
        }
    }

    void clear() {
        memset(chd, 0, sizeof(int) * size * MAXC);
        size = 1;
    }
} trie;







signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n, m; cin >> n >> m >> K;

    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        trie.add(a);
    }

    for (int i = 0; i < m; i++) {
        int a; cin >> a;
        trie.solve(a);
    }


    cout << res << '\n';





















    return 0;
}