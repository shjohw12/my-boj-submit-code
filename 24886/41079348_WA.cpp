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
















int f(char a, char b) {
    if (a > b) {
        swap(a, b);
    }

    if (a == 'H' && b == 'K') {
        return 0;
    }
    if (a == 'H' && b == 'S') {
        return 1;
    }
    if (a == 'K' && b == 'S') {
        return 2;
    }

    assert(0);
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, s, k, h; cin >> n >> s >> k >> h;

    string A; cin >> A;

    int res = 0;

    vector<int> used(n);

    for (int i = 0; i < n - 2; i++) {
        if (A[i] == 'S' && A[i + 1] == 'K' && A[i + 2] == 'H') {
            used[i] = used[i + 1] = used[i + 2] = 1;
            ++res;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        if (used[i]) {
            continue;
        }
        if (h > 0 && used[i + 1] == 0 && A[i] == 'S' && A[i + 1] == 'K') {
            used[i + 1] = 1;
            --h;
            ++res;
        }
    }


    for (int i = 0; i < n - 1; i++) {
        if (used[i]) {
            continue;
        }
        if (k > 0 && used[i + 1] == 0 && A[i] == 'S' && A[i + 1] == 'H') {
            used[i + 1] = 1;
            --k;
            ++res;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        if (used[i]) {
            continue;
        }
        if (s > 0 && used[i + 1] == 0 && A[i] == 'K' && A[i + 1] == 'H') {
            used[i + 1] = 1;
            --s;
            ++res;
        }
    }

    int cnt[3] = { 0,0,0 };

    for (int i = 0; i < n; i++) {
        if (used[i]) {
            continue;
        }
        if (A[i] == 'S') {
            ++cnt[0];
        }
        else if (A[i] == 'K') {
            ++cnt[1];
        }
        else {
            ++cnt[2];
        }
    }

    priority_queue<pair<int, char>> pq;

    pq.emplace(s, 'S');
    pq.emplace(k, 'K');
    pq.emplace(h, 'H');

    while (1) {
        auto [mx1, c1] = pq.top(); pq.pop();
        auto [mx2, c2] = pq.top(); pq.pop();
        auto [mx3, c3] = pq.top(); pq.pop();

        int t = f(c1, c2);
        if (cnt[t] > 0 && mx1 > 0 && mx2 > 0) {
            --cnt[t];
            ++res;
            --mx1, --mx2;
            pq.emplace(mx1, c1);
            pq.emplace(mx2, c2);
            pq.emplace(mx3, c3);
            continue;
        }
        t = f(c1, c3);
        if (cnt[t] > 0 && mx1 > 0 && mx3 > 0) {
            --cnt[t];
            ++res;
            --mx1, --mx3;
            pq.emplace(mx1, c1);
            pq.emplace(mx2, c2);
            pq.emplace(mx3, c3);
            continue;
        }

        t = f(c2, c3);
        if (cnt[t] > 0 && mx2 > 0 && mx3 > 0) {
            --cnt[t];
            ++res;
            --mx2, --mx3;
            pq.emplace(mx1, c1);
            pq.emplace(mx2, c2);
            pq.emplace(mx3, c3);
            continue;
        }

        break;


    }



    pq.pop();
    pq.pop();

    res += pq.top().first;


    cout << res << '\n';





















    return 0;
}