#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

bool chk[1010];

struct trie {
    int chd[1010*4040][26];
    bool output[1010*4040];

    int sz = 1;

    void insert(string &s) {
        int cur = 0;
        for (auto &i : s) {
            int nxt = i - 'a';
            if (!chd[cur][nxt]) {
                chd[cur][nxt] = sz++;
            }
            cur = chd[cur][nxt];
        }
        output[cur] = 1;
    }

    void mark(string &s) {
        int cur = 0;
        for (int i=0; i<sz(s) && i < 1000; i++) {
            int nxt = s[i] - 'a';
            if (!chd[cur][nxt]) return;
            cur = chd[cur][nxt];
            if (output[cur]) {
                chk[i] = 1;
            }
        }
    }

    bool solve(string &s) {
        int n = sz(s);
        int cur = 0;
        for (int i=0; i<sz(s) && i < 1000; i++) {
            if (n-2 - i < 0) return 0;
            int nxt = s[i] - 'a';
            if (!chd[cur][nxt]) return 0;
            cur = chd[cur][nxt];
            if (output[cur] && n-2 - i < 1000) {
                if (chk[n-2-i]) return 1;
            }
        }
        return 0;
    }
};

trie T1,T2;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    while (n--) {
        string s; cin>>s;
        T1.insert(s);
    }
    while (m--) {
        string s; cin>>s;
        reverse(all(s));
        T2.insert(s);
    }

    int q; cin>>q;
    while (q--) {
        memset(chk, 0, sizeof chk);
        string s; cin>>s;
        T1.mark(s);
        reverse(all(s));
        cout<<(T2.solve(s) ? "Yes" : "No")<<'\n';
    }

    return 0;
}