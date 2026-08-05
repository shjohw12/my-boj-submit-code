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

vector <int> tree[nsize*2];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        tree[n+i].pb(t);
    }
    for (int i = n-1; i > 0; i--) {
        vector <int> v1 = tree[i*2];
        vector <int> v2 = tree[i*2+1];
        vector <int>::iterator i1 = v1.begin();
        vector <int>::iterator i2 = v2.begin();
        while (i1 != v1.end() && i2 != v2.end()) {
            if (*i1 < *i2) {
                tree[i].pb(*i1);
                i1++;
            }
            else {
                tree[i].pb(*i2);
                i2++;
            }
        }
        if (i1 == v1.end()) {
            for (; i2 != v2.end(); i2++) tree[i].pb(*i2);
        }
        else {
            for (; i1 != v1.end(); i1++) tree[i].pb(*i1);
        }
    }
    int m;
    scanf(" %d", &m);
    while (m--) {
        int a, b, k;
        scanf(" %d %d %d", &a, &b, &k);
        a--;
        int res = 0;
        for (a += n, b += n; a < b; a /= 2, b /= 2) {
            vector <int> v;
            if (a & 1) {
                v = tree[a++];
                int l = 0;
                int r = v.size() - 1;
                int h;
                while (1) {
                    h = (l + r) / 2;
                    if (l == h) break;
                    if (v[h] <= k) l = h;
                    else r = h;
                }
                int start;
                if (v[r] <= k) start = r + 1;
                else if (v[l] > k) start = l;
                else start = r;
                res += v.size() - start;
            }
            if (b & 1) {
                v = tree[--b];
                int l = 0;
                int r = v.size() - 1;
                int h;
                while (1) {
                    h = (l + r) / 2;
                    if (l == h) break;
                    if (v[h] <= k) l = h;
                    else r = h;
                }
                int start;
                if (v[r] <= k) start = r + 1;
                else if (v[l] > k) start = l;
                else start = r;
                res += v.size() - start;
            }
        }
        printf("%d\n", res);
    }
    return 0;
}