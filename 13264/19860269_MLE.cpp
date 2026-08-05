#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;
int l;

struct trie {
    bool fin;
    trie* next[26];
    trie() : fin(false) {
        memset(next, 0, sizeof(next));
    }
    ~trie() {
        for (int i = 0; i < 26; i++) {
            if (next[i]) delete next[i];
        }
    }
    void insert(const char* key) {
        if (*key == 0) fin = true;
        else {
            int cur = *key - 'a';
            if (!next[cur]) {
                next[cur] = new trie();
            }
            next[cur] -> insert(key + 1);
        }
    }
    void search(int len) {
        if (fin) printf("%d\n", l - len);
        for (int i = 0; i < 26; i++) {
            if (next[i]) next[i] -> search(len+1);
        }
    }
};

char str[nsize];
int main() {
    scanf("%s", str);
    l = strlen(str);
    for (int i = 0; i < 26; i++) {
        trie* root = new trie();
        for (int j = 0; j < l; j++) {
            if (str[j]-'a' == i)
            root -> insert(str+j);
        }
        root -> search(0);
        delete root;
    }
    return 0;
}