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
    trie* next[26];
    trie():fin(false) {
        memset(next, 0, sizeof(next));
    }
    ~trie() {
        for (int i=0; i<26; i++) {
            if (next[i]) delete next[i];
        }
    }
    void insert(const char *key) {
        if (!*key) fin = true;
        else {
            int cur = *key-'a';
            if (!next[cur]) {
                next[cur] = new trie();
            }
            next[cur]->insert(key+1);
        }
    }
    bool check(const char *key) {
        if (!*key) {
            return fin ? true : false;
        }
        int cur = *key-'a';
        if (!next[cur]) return false;
        return next[cur]->check(key+1);
    }
};

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    trie *root = new trie;
    while (n--) {
        char str[505]; cin>>str;
        root->insert(str);
    }
    int res = 0;
    while (m--) {
        char str[505]; cin>>str;
        if (root->check(str)) res++;
    }
    cout << res << '\n';
    return 0;
}