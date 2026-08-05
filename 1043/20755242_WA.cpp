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
    int res = 0;
    while (m--) {
        int k;
        scanf("%d", &k);
        while (k--) {
            int a;
            scanf("%d", &a);
            if (s.count(a) > 0) break;
        }
        if (k < 0) res++;
    }
    printf("%d\n", res);
    return 0;
}