#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

set <int> s;
vector <int> party[55];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    int t;
    scanf("%d", &t);
    while (t--) {
        int a;
        scanf("%d", &a);
        s.insert(a);
    }
    for (int i = 1; i <= m; i++) {
        int k;
        scanf("%d", &k);
        bool lie = true;
        for (int j = 1; j <= k; j++) {
            int a;
            scanf("%d", &a);
            party[i].pb(a);
            if (s.count(a) > 0) lie = false;
        }
        if (!lie) {
            for (int a : party[i]) s.insert(a);
        }
    }
    int res = 0;
    for (int i = 1; i <= m; i++) {
        int j;
        for (j = 0; j < party[i].size(); j++) {
            if (s.count(party[i][j]) > 0) break;
        }
        if (j >= party[i].size()) res++;
    }
    printf("%d\n", res);
    return 0;
}