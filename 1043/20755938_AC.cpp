#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int Set[55];
set <int> s1,s2;
vector <int> party[55];

int Find(int a) {
    if (Set[a] == a) return a;
    return Set[a] = Find(Set[a]);
}

void Union(int a, int b) {
    a = Find(a), b = Find(b);
    if (a != b) Set[a] = b;
}

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i = 1; i <= n; i++) Set[i] = i;
    int t;
    scanf("%d", &t);
    while (t--) {
        int a;
        scanf("%d", &a);
        s1.insert(a);
    }
    for (int i = 0; i < m; i++) {
        scanf("%d", &t);
        if (!t) continue;
        int prev;
        scanf("%d", &prev);
        party[i].pb(prev);
        while (--t) {
            int cur;
            scanf("%d", &cur);
            party[i].pb(cur);
            Union(prev, cur);
            prev = cur;
        }
    }
    for (int a : s1) {
        for (int i = 1; i <= n; i++) {
            if (i == a) continue;
            if (Find(a) == Find(i)) s2.insert(i);
        }
    }
    int ans = 0;
    for (int i = 0; i < m; i++) {
        int j;
        for (j = 0; j < party[i].size(); j++) {
            if (s1.count(party[i][j]) > 0 || s2.count(party[i][j]) > 0) break;
        }
        if (j >= party[i].size()) ans++;
    }
    printf("%d\n", ans);
    return 0;
}