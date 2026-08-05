#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct LCP {
    // group[i] : suffix[i] 의 그룹 번호
    // sa[i] : 사전순으로 i번째 접미사의 suffix 값
    // lcp[i] : 사전순으로 i, i+1번째 접미사의 최대 공통 prefix
    vector<int> group, tmp, sa, lcp, cnt;
    string s;
    int n, tok;

    LCP(string &s, int tok) : s(s), n(sz(s)), tok(tok) {
        group.resize(n + 5);
        tmp.resize(n + 5);
        sa.resize(n + 5);
        lcp.resize(n + 5);
        cnt.resize(max(n, int(128)) + 5);

        for (int i = 0; i < n; i++) {
            // sa는 0~n-1 의 값 가짐
            sa[i] = i;
            // 처음에는 맨 앞 글자로 그룹 번호 부여
            group[i] = s[i];
        }
        group[n] = tmp[n] = 0;

        for (int k = 1;; k <<= 1) {
            // 앞 [k, 2*k) 글자를 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[group[min(i + k, n)]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }

            // tmp[i] : 앞 [k, 2*k) 글자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i = n - 1; ~i; i--) {
                tmp[--cnt[group[min(i + k, n)]]] = i;
            }

            // 앞 [0, k) 글자를 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[group[i]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }

            // sa[i] : 앞 [0, 2*k) 글자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i = n - 1; ~i; i--) {
                sa[--cnt[group[tmp[i]]]] = tmp[i];
            }

            // tmp[sa[i]] : sa[i]의 그룹 번호, group의 임시 값
            tmp[sa[0]] = 1;
            for (int i = 1; i < n; i++) {
                tmp[sa[i]] = tmp[sa[i - 1]] +
                    (group[sa[i - 1]] != group[sa[i]] || group[sa[i - 1] + k] != group[sa[i] + k]);
            }

            swap(group, tmp);

            if (group[sa[n - 1]] == n) break;
        }

        for (int i = 0; i < n; i++) --group[i];
        // 이제 group[sa[i]] = i가 성립
        // 즉, group[i] : sa의 역함수, suffix[i] 의 sa 값(suffix[i] 가 사전순으로 몇번째?)

        for (int i = 0, k = 0; i < n; i++) {
            if (group[i] == n - 1) continue;
            for (int j = sa[group[i] + 1]; s[i + k] == s[j + k]; k++);
            lcp[group[i]] = k;
            if (k) --k;
        }
        // lcp 문제에서 인덱스 넘어가는 것 주의
    }

    void solve(vector<pi> &seg) {
        for (int i = 0; i < n - 1; i++) {
            if (lcp[i] <= 1) continue;
            int a = sa[i], b = sa[i + 1];
            if (a > b) swap(a, b);
            if (a < tok && b > tok) seg.push_back(pi(a, a + lcp[i] - 1));
        }
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;

    while (TC--) {
        string s, t; cin >> s >> t;

        int n = sz(s);

        vector<int> match(n + 5, -1);
        vector<int> st;

        for (int i = 0; i < n; i++) {
            if (s[i] == '(') st.push_back(i);
            else if (sz(st)) {
                match[st.back()] = i;
                match[i] = st.back();
                st.pop_back();
            }
        }

        // for (int i = 0; i < n; i++) {
            // cout << i << ' ' << match[i] << '\n';
        // }

        s.push_back('#'); s += t;
        LCP lcp(s, n);

        vector<pi> seg;
        lcp.solve(seg);


        sort(all(seg), [](pi l, pi r) {
            return l.first != r.first ? l.first < r.first : l.second > r.second;
        });

        int pr = -1;

        vector<pi> swp;

        for (auto [l, r] : seg) {
            if (pr < r) {
                swp.push_back(pi(l, 0));
                swp.push_back(pi(r, 1));
                pr = r;
            }
        }

        sort(all(swp), greater<pi>());

        // <le,ri>
        deque<pi> dq;

        queue<int> x;

        int res = 0;

        for (int i = 0; i < n; i++) {
            while (sz(swp) && swp.back().first == i && swp.back().second == 0) {
                x.push(i);
                swp.pop_back();
            }

            // cout << i << '\n';
            // for (auto [l, r] : dq) cout << l << ' ' << r << endl;

            if (match[i] != -1 && match[i] < i) {
                pi p = pi(-1, -1);
                if (match[i] == i - 1) {
                    if (sz(x) && x.front() <= match[i]) p = pi(match[i], i);
                }
                else if (sz(dq) && dq.back().first == match[i] + 1 && dq.back().second == i - 1) {
                    if (sz(x) && x.front() <= match[i]) {
                        p = pi(match[i], i);
                        dq.pop_back();
                    }
                }

                if (p.first != -1) {
                    if (sz(dq) && dq.back().second == p.first - 1) {
                        dq.back().second = p.second;
                    }
                    else {
                        dq.push_back(p);
                    }
                }

                if (sz(dq)) res = max(res, dq.back().second - dq.back().first + 1);
            }

            for (int i = 1; i < sz(dq); i++) {
                assert(dq[i].first > dq[i - 1].second + 1);
            }


            // cout << i << '\n';
            // for (auto [l, r] : dq) cout << l << ' ' << r << endl;

            while (sz(swp) && swp.back().first == i) {
                int le = x.front(); x.pop();
                int ri = sz(x) ? x.front() - 1 : i;
                int mx = -1;
                for (int j = le; j <= ri; j++) {
                    if (j < match[j]) mx = max(mx, match[j]);
                }
                mx = min(mx, i);
                int idx = lower_bound(all(dq), pi(mx, inf)) - dq.begin() - 1;
                if (idx >= 0) {
                    for (int tt = idx; tt; tt--) {
                        dq.pop_front();
                    }
                    assert(sz(dq));
                    if (mx >= dq.front().second) dq.pop_front();
                    else {
                        assert((dq.front().second - mx) % 2 == 0);
                        dq.front().first = mx + 1;
                    }
                }
                swp.pop_back();
            }
            // cout << i << '\n';
            // for (auto [l, r] : dq) cout << l << ' ' << r << endl;
        }


        cout << res << '\n';
    }


    return 0;
}