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
const int nsize = 1e6+2;

char t[nsize];
char p[nsize];
int pi[nsize];
vector <int> res;
int main() {
    scanf("%[^\n]s", t);
    getchar();
    scanf("%[^\n]s", p);
    int tlen = strlen(t), plen = strlen(p);
    int j = 0;
    for (int i = 1; i < plen; i++) {
        while (j > 0 && p[i] != p[j]) j = pi[j-1];
        if (p[i] == p[j]) pi[i] = ++j;
    }
    j = 0;
    for (int i = 0; i < tlen; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j-1];
        if (t[i] == p[j]) {
            if (j == plen - 1) {
                res.pb(i - plen + 2);
                j = pi[j];
            }
            else j++;
        }
    }
    printf("%d\n", res.size());
    for (int i : res) printf("%d ", i);
    return 0;
}