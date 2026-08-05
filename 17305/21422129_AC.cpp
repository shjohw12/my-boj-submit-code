#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 25e4+5;

vector <int> v[2];
ll ps[2][N];
int main() {
    int n, w;
    scanf("%d%d", &n,&w);
    v[0].pb(0); v[1].pb(0);
    while (n--) {
        int a, b;
        scanf("%d%d", &a,&b);
        v[a==3?0:1].pb(b);
    }
    sort(v[0].begin()+1, v[0].end(), greater<int>());
    sort(v[1].begin()+1, v[1].end(), greater<int>());
    for (int i=1; i<v[0].size(); i++) {
        ps[0][i] = ps[0][i-1] + v[0][i];
    }
    for (int i=1; i<v[1].size(); i++) {
        ps[1][i] = ps[1][i-1] + v[1][i];
    }
    ll res = 0;
    for (int i=0;; i++) {
        if (3*i > w || i > v[0].size()-1) break;
        ll tmp = ps[0][i];
        int cnt = (w-3*i)/5;
        res = max(res, ps[1][min(cnt, int(v[1].size()-1))] + tmp);
    }
    printf("%lld\n", res);
    return 0;
}