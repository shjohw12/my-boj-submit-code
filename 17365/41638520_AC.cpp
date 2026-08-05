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
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << "(", t) << ")";
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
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

















char S[200200];
int dp[200200];

const int mod = int(1e9) + 7;



const int MAXN = 1001001;
const int MAXC = 26;


// MAXN = 문자열 개수 * 문자열 크기
// MAXC = 문자 개수

struct Trie {
    int chd[MAXN][MAXC];
    int cnt[MAXN];
    // bool output[MAXN];
    int size = 1;

    int c2i(char c) {
        return c - 'a';
        // return c - 'A';
        // return c - '0';
    }

    void add(string &s) {
        int cur = 0;
        for (auto i : s) {
            int nxt = c2i(i);
            if (chd[cur][nxt] == 0) {
                // output[size] = false;
                chd[cur][nxt] = size++;
            }
            cur = chd[cur][nxt];
            ++cnt[cur];
        }
        // output[cur] = true;
    }

    // int find(string &s) {
    //     int cur = 0;
    //     for (auto i : s) {
    //         int nxt = c2i(i);
    //         if (chd[cur][nxt] == 0) {
    //             return -1;
    //         }
    //         cur = chd[cur][nxt];
    //     }
    //     return output[cur] ? cur : -1;
    // }

    void clear() {
        memset(chd, 0, sizeof(int) * size * MAXC);
        size = 1;
    }
} trie;





void add(int &x, int y) {
    x += y;
    if (x >= mod) {
        x -= mod;
    }
    if (x < 0) {
        x += mod;
    }
}


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        string s; cin >> s;
        trie.add(s);
    }

    cin >> (S + 1);

    n = strlen(S + 1);

    dp[n + 1] = 1;

    for (int i = n; i >= 1; i--) {
        int cur = 0;
        for (int j = i; j <= n; j++) {
            int nxt = trie.c2i(S[j]);
            if (trie.chd[cur][nxt] == 0) {
                break;
            }
            cur = trie.chd[cur][nxt];
            add(dp[i], dp[j + 1] * trie.cnt[cur] % mod);
        }
    }

    cout << dp[1] << '\n';























    return 0;
}