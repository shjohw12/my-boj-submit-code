#include<bits/stdc++.h>
// #define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

// struct node {
    // int chd[26];
    // int cnt;
    // int& operator[](int idx) {
        // return chd[idx];
    // }
    // node() {
        // cnt=0;
        // memset(chd, 0, sizeof chd);
    // }
// };

int trie[26][105*10010];
int Cnt[105*10010];
int sz;

void Insert(deque<char> &dq) {
    int idx = 0;
    for (auto &i : dq) {
        int cur = i-'a';
        if (!trie[cur][idx]) {
            trie[cur][idx] = sz;
            Cnt[sz++] = 0;
        }
        idx = trie[cur][idx];
        ++Cnt[idx];
    }
}

string Find(int m, int k) {
    string res;
    int idx = 0;
    bool flag = false;
    while (1) {
        for (int i=0; i<k; i++) {
            if (!trie[i][idx]) {
                res.pb('a'+i);
                flag = true;
                break;
            }
        }
        if (flag) break;
        pi nxt = mp(Cnt[trie[0][idx]], 0);
        for (int i=1; i<k; i++) {
            nxt = min(nxt, mp(Cnt[trie[i][idx]], i));
        }
        res.pb('a'+nxt.y);
        idx = trie[nxt.y][idx];
    }
    while (sz(res) < m) res.pb('a');
    return res;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    deque<char> dq;
    for (int tc=1; tc<=TC; tc++) {
        int n,m,k; cin>>n>>m>>k;
        string s; cin>>s;
        if (m>n || k==1) {
            while (m--) cout<<'a';
            cout<<'\n';
            continue;
        }
        sz = 1;
        for (int i=0; i<k; i++) {
            memset(trie[i], 0, sizeof(int)*(n*m+5));
        }
        dq.clear();
        dq.pb(0);
        for (int i=0; i<m-1; i++) dq.pb(s[i]);
        for (int i=m-1; i<n; i++) {
            dq.pb(s[i]); dq.pop_front();
            Insert(dq);
        }
        cout<<Find(m, k)<<'\n';
    }
    return 0;
}