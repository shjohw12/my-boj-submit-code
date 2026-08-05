#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, pii> piii;
const int nsize = 1e5+5;
const int msize = 1e6+5;

piii path[msize];
int Set[nsize];

int Find(int a) {
    if (Set[a] == a) return a;
    return Set[a] = Find(Set[a]);
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        path[i] = {c, {a,b}};
    }
    sort(path, path+m);
    for (int i = 1; i <= n; i++) Set[i] = i;
    int res = 0, M;
    for (int i = 0, j = 0; j < n-1 ; i++) {
        int a = Find(path[i].se.fi), b = Find(path[i].se.se);
        if (a != b) {
            Set[a] = b;
            j++;
            M = path[i].fi;
            res += M;
        }
    }
    printf("%d", res - M);
    return 0;
}