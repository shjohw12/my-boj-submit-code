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




struct Sa {
    // group[i] = suffix[i] 의 그룹 번호
    // sa[i] = 사전순으로 i번째 접미사의 suffix 값
    // lcp[i] = 사전순으로 i, i+1번째 접미사의 최대 공통 prefix
    int n;
    string s;
    vector<int> group, tmp, sa, lcp, cnt;

    Sa(string s) : n(sz(s)), s(s), group(n + 1), tmp(n + 1), sa(n + 1), lcp(n + 1), cnt(max(n, int(128)) + 1) {
        for (int i = 0; i < n; i++) {
            // sa는 0 ~ n-1 의 값 가짐
            sa[i] = i;
            // 처음에는 맨 앞 문자로 그룹 번호 부여
            group[i] = s[i];
        }
        group[n] = tmp[n] = 0;
        for (int k = 1;; k <<= 1) {
            // [k, 2k) 문자를 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[group[min(i + k, n)]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            // tmp[i] = [k, 2k) 문자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i = n - 1; i >= 0; i--) {
                tmp[--cnt[group[min(i + k, n)]]] = i;
            }
            // [0, k) 문자 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[group[i]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            // sa[i] = [0, 2k) 문자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i = n - 1; i >= 0; i--) {
                sa[--cnt[group[tmp[i]]]] = tmp[i];
            }
            // tmp[sa[i]] = sa[i]의 그룹 번호, group의 임시 값
            tmp[sa[0]] = 1;
            for (int i = 1; i < n; i++) {
                tmp[sa[i]] = tmp[sa[i - 1]] + (group[sa[i - 1]] != group[sa[i]] || group[sa[i - 1] + k] != group[sa[i] + k]);
            }
            swap(group, tmp);
            if (group[sa[n - 1]] == n) {
                break;
            }
        }
        for (int i = 0; i < n; i++) {
            --group[i];
        }
        // 이제 group[sa[i]] = i가 성립
        // 즉, group[i] = sa의 역함수, suffix[i] 의 sa 값(suffix[i] 가 사전순으로 몇번째?)
        for (int i = 0, k = 0; i < n; i++) {
            if (group[i] == n - 1) {
                continue;
            }
            for (int j = sa[group[i] + 1]; s[i + k] == s[j + k]; k++);
            lcp[group[i]] = k;
            if (k) {
                --k;
            }
        }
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

    int n;
    string s;
    cin >> n >> s;

    Sa sa(s);

    int res = 0;

    for (int i = 0; i < n; i++) {
        res = max(res, sa.lcp[i]);
    }

    cout << res << '\n';


















    return 0;
}