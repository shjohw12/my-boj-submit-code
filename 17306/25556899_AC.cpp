#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int res = 0;

struct trie {
    trie* nxt[2];
    trie() {
        memset(nxt, 0, sizeof(nxt));
    }
    ~trie() {
        for (int i=0; i<2; i++) {
            if (nxt[i]) delete nxt[i];
        }
    }
    void insert(int x, int idx) {
        if (idx==-1) return;
        bool f = x & (1LL<<idx);
        if (!nxt[f]) {
            nxt[f] = new trie();
            ++res;
        }
        nxt[f]->insert(x, idx-1);
    }
};

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    int A[250250];
    for (int i=1; i<=n; i++) cin>>A[i];
    int lca = A[1];
    for (int i=2; i<=n; i++) {
        int cur = A[i];
        if (lca > cur) swap(lca, cur);
        int cnt = __builtin_clzll(lca) - __builtin_clzll(cur);
        while (cnt--) cur>>=1;
        while (lca != cur) {
            lca>>=1; cur>>=1;
        }
    }
    trie *root = new trie;
    for (int i=1; i<=n; i++) {
        root->insert(A[i], 63 - __builtin_clzll(A[i]));
    }
    while (lca != 1) {
        lca>>=1;
        res--;
    }
    cout<<res<<'\n';
    return 0;
}