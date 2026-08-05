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
const int nsize = 1e4+1;

bool valid;
bool alloc;

struct trie {
    bool fin;
    trie* next[10];
    trie() : fin(false) {
        memset(next, 0, sizeof(next));
    }
    ~trie() {
        for (int i = 0; i < 10; i++) {
            if (next[i]) delete next[i];
        }
    }
    void insert(const char* key) {
        if (*key == 0) fin = true;
        else {
            int cur = *key - '0';
            if (!next[cur]) {
                alloc = true;
                next[cur] = new trie();
            }
            if (next[cur] -> fin) valid = false;
            else next[cur] -> insert(key + 1);
        }
    }
};

int main() {
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int n;
        scanf(" %d", &n);
        trie* root = new trie;
        valid = true;
        while (n--) {
            char buf[11];
            scanf(" %s", buf);
            alloc = false;
            if (valid) {
                root -> insert(buf);
                if (!alloc) valid = false;
            }
        }
        printf("%s\n", valid ? "YES" : "NO");
        delete root;
    }
    return 0;
}