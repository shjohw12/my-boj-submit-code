#include <bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr ll MINF = 0xc0c0c0c0c0c0c0c0;

// MAXN = 문자열 개수 * 문자열 크기
// MAXC = 문자 개수

const int MAXN = 1010 * 1010;
const int MAXC = 26;

struct Trie {
    int chd[MAXN][MAXC];
    int cnt[MAXN];
    int size = 1;

    int c2i(char c) {
        return c - 'a';
        // return c - 'A';
        // return c - '0';
    }

    void add(string s, int v) {
        int nidx = 0;
        for (auto x : s) {
            int nxt = c2i(x);
            if (chd[nidx][nxt] == 0) {
                chd[nidx][nxt] = size++;
            }
            nidx = chd[nidx][nxt];
            cnt[nidx] += v;
        }
    }

    vector<int> solve(string s) {
        vector<int> res = vector<int>(sz(s));

        int nidx = 0;
        for (int i = 0; i < sz(s); i++) {
            int nxt = c2i(s[i]);
            if (chd[nidx][nxt] == 0) {
                break;
            }
            nidx = chd[nidx][nxt];
            res[i] = cnt[nidx];
        }

        return res;
    }
} trie[2];

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int Q;
    cin >> Q;
    while (Q--) {
        string type;
        cin >> type;

        if (type == "add") {
            cin >> type;
            string s;
            cin >> s;
            if (type == "A") {
                trie[0].add(s, 1);
            } else {
                reverse(all(s));
                trie[1].add(s, 1);
            }
        } else if (type == "delete") {
            cin >> type;
            string s;
            cin >> s;
            if (type == "A") {
                trie[0].add(s, -1);
            } else {
                reverse(all(s));
                trie[1].add(s, -1);
            }
        } else {
            string s;
            cin >> s;

            vector<int> a = trie[0].solve(s);
            reverse(all(s));
            vector<int> b = trie[1].solve(s);

            int res = 0;

            for (int i = 0; i < sz(s) - 1; i++) {
                res += a[i] * b[sz(s) - 2 - i];
            }

            cout << res << '\n';
        }
    }

    return 0;
}