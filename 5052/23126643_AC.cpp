#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

struct trie {
    bool fin;
    int chd;
    trie* next[10];
    trie():fin(false), chd(0) {
        memset(next, 0, sizeof(next));
    }
    ~trie() {
        for (int i=0; i<10; i++) {
            if (next[i]) delete next[i];
        }
    }
    bool insert(const char* key) {
        if (!*key) {
            fin = true;
            return !chd;
        }
        else {
            int nxt = *key-'0';
            if (!next[nxt]) next[nxt] = new trie;
            chd++;
            return !fin && next[nxt]->insert(key+1);
        }
    }
};

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        trie *root = new trie;
        bool flag = true;
        for (int i=1; i<=n; i++) {
            char str[15]; cin>>str;
            if (flag && !root->insert(str)) flag = false;
        }
        cout << (flag ? "YES" : "NO") << '\n';
        delete root;
    }
    return 0;
}