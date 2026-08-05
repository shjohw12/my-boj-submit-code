#include<bits/stdc++.h>
#define int long long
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

struct node {
    bool remove;
    bool exist;
    node() {
        remove=exist=0;
    }
};

inline int c2i(char x) {
    if (x >= 'a' && x <= 'z') return x-'a';
    if (x >= 'A' && x <= 'Z') return x-'A'+26;
    if (x >= '0' && x <= '9') return x-'0'+52;
    return 62;
}

int Chd[63][25*2020];
node trie[25*2020];
int sz;


void Insert(string &s, bool b) {
    int idx = 0;
    for (auto &i : s) {
        int cur = c2i(i);
        if (!Chd[cur][idx]) {
            Chd[cur][idx] = sz;
            trie[sz++] = node();
        }
        idx = Chd[cur][idx];
    }
    if (b) trie[idx].exist = 1;
    else trie[idx].remove = 1;
}

pi dfs(int idx) {
    int cnt = trie[idx].remove;
    int exist = trie[idx].exist;
    for (int i=0; i<63; i++) {
        if (Chd[i][idx]) {
            pi ret = dfs(Chd[i][idx]);
            cnt += ret.x;
            exist |= ret.y;
        }
    }
    if (!exist) return mp(1, 0);
    return mp(cnt, 1);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        sz = 1;
        int n; cin>>n;
        while (n--) {
            string s; cin>>s;
            Insert(s, false);
        }
        cin>>n;
        while (n--) {
            string s; cin>>s;
            Insert(s, true);
        }
        cout<<dfs(0).x<<'\n';
        for (int i=0; i<63; i++) {
            memset(Chd[i], 0, sizeof(node)*sz);
        }
    }
    return 0;
}