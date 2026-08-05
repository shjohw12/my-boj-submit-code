// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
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














struct Sa {
    int n;
    vector<int> sa, rnk, rnk_nxt, idx, cnt, lcp;

    Sa(string s) : n(sz(s)), sa(n), rnk(2 * n), rnk_nxt(2 * n), idx(n), cnt(max(n, int(128)) + 1), lcp(n) {
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rnk[i] = s[i];
        }
        for (int d = 1;; d <<= 1) {
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i + d]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                idx[--cnt[rnk[i + d]]] = i;
            }
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                sa[--cnt[rnk[idx[i]]]] = idx[i];
            }
            rnk_nxt[sa[0]] = 1;
            for (int i = 1; i < n; i++) {
                rnk_nxt[sa[i]] = rnk_nxt[sa[i - 1]] + (rnk[sa[i - 1]] != rnk[sa[i]] || rnk[sa[i - 1] + d] != rnk[sa[i] + d]);
            }
            swap(rnk, rnk_nxt);
            if (rnk[sa[n - 1]] == n) {
                break;
            }
        }
        for (int i = 0; i < n; i++) {
            --rnk[i];
        }
        for (int i = 0, k = 0; i < n; i++) {
            if (rnk[i] != n - 1) {
                int j = sa[rnk[i] + 1];
                while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                    ++k;
                }
                lcp[rnk[i]] = k ? k-- : 0;
            }
        }
    }

};




int idx[1001001];



struct heapset {
    priority_queue<int, vector<int>, greater<int>> pq, ers;

    void push(int x) {
        pq.push(x);
    }

    void erase(int x) {
        ers.push(x);
    }

    int top() {
        while (sz(pq) && sz(ers) && pq.top() == ers.top()) {
            pq.pop();
            ers.pop();
        }
        return pq.top();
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
    string s;
    for (int i = 0; i < n; i++) {
        string t; cin >> t;
        int j = sz(s);
        s += t;
        while (j < sz(s)) {
            idx[j] = i;
            ++j;
        }
        if (i != n - 1) {
            s.push_back('#');
        }
    }

    Sa sa(s);


    vector<int> ccnt(n);

    heapset pq;

    int i = n - 1;
    int j = i - 1;


    int res = 0;
    int cnt = 0;

    while (1) {
        while (cnt < n && j < sz(s) - 1) {
            ++j;
            if (++ccnt[idx[sa.sa[j]]] == 1) {
                ++cnt;
            }
            if (i < j) {
                pq.push(sa.lcp[j - 1]);
            }
        }
        debug(ccnt);
        debug(i, j);

        res = max(res, pq.top());

        if (j == sz(s) - 1) {
            break;
        }

        pq.erase(sa.lcp[i]);
        if (--ccnt[idx[sa.sa[i]]] == 0) {
            --cnt;
        }
        ++i;
    }



    cout << res << '\n';
















    return 0;
}