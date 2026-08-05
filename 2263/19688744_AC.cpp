#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+1;

int in[nsize];
int inidx[nsize];
int post[nsize];
int postidx[nsize];
pii node[nsize];

void f(int instart, int inend, int poststart, int postend) {
    int p = post[postend];
    int h = inidx[p];
    if (h < inend) {
        node[p].second = post[postend - 1];
        f(h + 1, inend, postend - inend + h, postend - 1);
    }
    if (h > instart) {
        node[p].first = post[postend - inend + h - 1];
        f(instart, h - 1, poststart, postend - inend + h - 1);
    }
}

void g(int vtx) {
    printf("%d ", vtx);
    if (node[vtx].first) g(node[vtx].first);
    if (node[vtx].second) g(node[vtx].second);
}

int main() {
    int n;
    scanf(" %d", &n);
    for (int i = 1; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        in[i] = t;
        inidx[t] = i;
    }
    for (int i = 1; i <= n; i++) {
        int t;
        scanf(" %d", &t);
        post[i] = t;
        postidx[t] = i;
    }
    f(1, n, 1, n);
    g(post[n]);
    return 0;
}