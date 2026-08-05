#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;

int t = 1;
char s[nsize];
int g[nsize];
int ng[nsize];
int sa[nsize];
int rnk[nsize];
int lcp[nsize];

bool cmp(int i, int j) {
    if (g[i] != g[j]) return g[i] < g[j];
    return g[i+t] < g[j+t];
}

int main() {
    scanf("%s", s);
    int l = strlen(s);
    for (int i = 0; i < l; i++) {
        g[i] = s[i];
        sa[i] = i;
    }
    g[l] = -1;
    while (t <= l) {
        sort(sa, sa+l, cmp);
        ng[l] = -1;
        ng[sa[0]] = 0;
        for (int i = 1; i < l; i++) {
            if (cmp(sa[i-1], sa[i])) ng[sa[i]] = ng[sa[i-1]] + 1;
            else ng[sa[i]] = ng[sa[i-1]];
        }
        for (int i = 0; i < l; i++) g[i] = ng[i];
        t <<= 1;
    }
    for (int i = 0; i < l; i++) {
        rnk[sa[i]] = i;
    }
    int h = 0;
    for (int i = 0; i < l; i++) {
        if (rnk[i] > 0) {
            int j = sa[rnk[i] - 1];
            while (s[i+h] == s[j+h]) h++;
            lcp[rnk[i]] = h;
        }
        if (h > 0) h--;
    }
    for (int i = 0; i < l; i++) printf("%d ", sa[i]+1);
    printf("\nx ");
    for (int i = 1; i < l; i++) printf("%d ", lcp[i]);
    return 0;
}