#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef tuple <int, int, int> tp;
const int nmax = 2e5+5;

vector <tp> v;
multiset < pii, greater <pii> > ms;
map <int, int> m;
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int a,b,c;
        scanf("%d%d%d", &a,&b,&c);
        v.pb({a, b, 0});
        v.pb({c, -b, a});
    }
    sort(v.begin(), v.end());
    int prevh = 0;
    for (tp t : v) {
        int x = get<0>(t), h = get<1>(t);
        if (h > 0) ms.insert({h, x});
        else ms.erase({-h, get<2>(t)});
        int maxh = ms.size() ? ms.begin() -> first : 0;
        if (maxh != prevh) {
            prevh = maxh;
            if (h > 0) m[x] = max(m[x], maxh);
            else {
                if (m.find(x) == m.end()) m[x] = maxh;
                else m[x] = min(m[x], maxh);
            }
        }
    }
    prevh = 0;
    for (pii p : m) {
        if (p.se != prevh) {
            prevh = p.se;
            printf("%d %d ", p.fi, p.se);
        }
    }
    return 0;
}