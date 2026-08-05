#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

vector <int> v[N];
bitset<N> res, aft, com;
int main() {
    int n,m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=m; i++) {
        int k;
        scanf("%d", &k);
        while (k--) {
            int a;
            scanf("%d", &a);
            v[i].pb(a);
        }
    }
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        if (a) aft[i] = res[i] = true;
    }
    for (int i=m; i>=1; i--) {
        bool zero = false;
        for (int a : v[i]) {
            if (!res[a]) {
                zero = true;
                break;
            }
        }
        if (!zero) continue;
        for (int a : v[i]) res[a] = false;
    }
    for (int i=1; i<=n; i++) com[i] = res[i];
    for (int i=1; i<=m; i++) {
        bool flag = false;
        for (int a : v[i]) {
            if (com[a]) {
                flag = true;
                break;
            }
        }
        if (flag) {
            for (int a : v[i]) com[a] = true;
        }
    }
    for (int i=1; i<=n; i++) {
        if (com[i] != aft[i]) {
            printf("NO");
            return 0;
        }
    }
    printf("YES\n");
    for (int i=1; i<=n; i++) printf("%d ", res[i] ? 1 : 0);
    return 0;
}