#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;


pii A[N];
vector <int> dp;
vector <int> number;
set <int> res;
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
        res.insert(a);
    }
    sort(A, A+n);
    dp.pb(0); dp.pb(A[0].se);
    number.pb(0); number.pb(A[0].fi);
    for (int i=1; i<n; i++) {
        int cur = A[i].se;
        if (cur > dp.back()) {
            dp.pb(cur);
            number.pb(A[i].fi);
        }
        else {
            int idx = lower_bound(dp.begin(), dp.end(), cur) - dp.begin();
            dp[idx] = cur;
            number[idx] = A[i].fi;
        }
    }
    int sz = dp.size() - 1;
    if (sz <= n-sz) {
        sort(number.begin(), number.end());
        printf("%d\n", number.size()-1);
        for (int i=1; i<number.size(); i++) printf("%d\n", number[i]);
        return 0;
    }
    for (int i=1; i<number.size(); i++) res.erase(number[i]);
    printf("%d\n", res.size());
    for (int a : res) printf("%d\n", a);

    return 0;
}