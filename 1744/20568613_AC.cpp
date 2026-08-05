#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

vector <ll> nn, pp;
int main() {
    int n;
    scanf("%d", &n);
    bool zero = false;
    while (n--) {
        ll a;
        scanf("%lld", &a);
        if (a < 0) nn.pb(a);
        else if (a > 0) pp.pb(a);
        else zero = true;
    }
    sort(nn.begin(), nn.end());
    sort(pp.begin(), pp.end(), greater<ll>());
    ll res = 0;
    for (int i = 0; i < nn.size(); i += 2) {
        if (i == nn.size() - 1) {
            res += zero ? 0 : nn[i];
            break;
        }
        res += nn[i] * nn[i+1];
    }
    for (int i = 0; i < pp.size(); i += 2) {
        if (i == pp.size() - 1) {
            res += pp[i];
            break;
        }
        if (pp[i] == 1 || pp[i+1] == 1) {
            for (int j = i; j < pp.size(); j++) res += pp[j];
            break;
        }
        res += pp[i] * pp[i+1];
    }
    printf("%lld", res);
    return 0;
}