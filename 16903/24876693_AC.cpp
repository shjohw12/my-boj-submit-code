#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

struct trie {
    int cnt;
    trie* nxt[2];
    trie(): cnt(0) {
        memset(nxt, 0, sizeof(nxt));
    }
    ~trie() {
        if (nxt[0]) delete nxt[0];
        if (nxt[1]) delete nxt[1];
    }
    void insert(int x, int idx) {
        this->cnt++;
        if (idx == -1) return;
        int t = !!(x & 1LL<<idx);
        if (!nxt[t]) {
            nxt[t] = new trie();
        }
        nxt[t]->insert(x, idx-1);
    }
    void remove(int x, int idx) {
        this->cnt--;
        if (idx == -1) return;
        int t = !!(x & 1LL<<idx);
        nxt[t]->remove(x, idx-1);
    }
    int Find(int x, int idx) {
        if (idx == -1) return x;
        int t = !!(x & 1LL<<idx);
        if (nxt[t^1] && nxt[t^1]->cnt) {
            return nxt[t^1]->Find(x|1LL<<idx, idx-1);
        }
        return nxt[t]->Find(t ? x^1LL<<idx : x, idx-1);
    }
};

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>m;
    trie *root = new trie();
    root->insert(0, 29);
    while (m--) {
        int t,x; cin>>t>>x;
        if (t==1) root->insert(x, 29);
        else if (t==2) root->remove(x, 29);
        else cout<<root->Find(x, 29)<<'\n';
    }
    delete root;
    return 0;
}