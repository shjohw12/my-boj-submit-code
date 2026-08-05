#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int nsize = 1e5+1;

char buf[nsize][81];
int res;

struct trie {
    char chd;
    trie* next[26];
    trie() : chd(0) {
        memset(next, 0, sizeof(next));
    }
    ~trie() {
        for (int i = 0; i < 26; i++) {
            if (next[i]) delete next[i];
        }
    }
    void insert(const char* key) {
        if (*key == 0) chd = -1;
        else {
            int cur = *key - 'a';
            if (!next[cur]) {
                next[cur] = new trie();
                if (chd >= 0) chd++;
            }
            next[cur] -> insert(key + 1);
        }
    }
    void Find(const char* key) {
        if (*key > 0) {
            int cur = *key - 'a';
            if (chd != 1) res++;
            next[cur] -> Find(key + 1);
        }
    }
};

int main() {
    int n;
    while (scanf(" %d", &n) != EOF) {
        res = 0;
        trie* root = new trie;
        for (int i = 0; i < n; i++) {
            scanf(" %s", buf+i);
            root -> insert(buf[i]);
        }
        for (int i = 0; i < n; i++) {
            root -> Find(buf[i]);
        }
        if (root -> chd == 1) res += n;
        delete root;
        printf("%.2f\n", res / double(n));
    }
    return 0;
}