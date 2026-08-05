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
int parnum[N*5];
set <int> s1, s2;
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
        s1.insert(a);
    }
    sort(A, A+n);
    dp.pb(0); dp.pb(A[0].se);
    number.pb(0); number.pb(A[0].fi);
    for (int i=1; i<n; i++) {
        int cur = A[i].se;
        if (cur > dp.back()) {
            dp.pb(cur);
            parnum[A[i].fi] = number.back();
            number.pb(A[i].fi);
        }
        else {
            int idx = lower_bound(dp.begin(), dp.end(), cur) - dp.begin();
            dp[idx] = cur;
            parnum[A[i].fi] = number[idx-1];
            number[idx] = A[i].fi;
        }
    }
    for (int i=number.back(); i != 0; i = parnum[i]) {
        s1.erase(i);
        s2.insert(i);
    }
    if (s1.size() <= s2.size()) {
        printf("%d\n", s1.size());
        for (int a : s1) printf("%d\n", a);
        return 0;
    }
    printf("%d\n", s2.size());
    for (int a : s2) printf("%d\n", a);
    return 0;
}