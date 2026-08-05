#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;
const int inf = 1e9;

int A[1005], B[1005];
map<int, int> aa, bb;
int main() {
    int k,n,m; scanf("%d%d",&k,&n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    scanf("%d", &m);
    for (int i=1; i<=m; i++) scanf("%d", B+i);
    for (int i=1; i<=n; i++) {
        int sum = 0;
        for (int j=i; j<=n; j++) {
            sum += A[j];
            aa[sum]++;
        }
    }
    for (int i=1; i<=m; i++) {
        int sum = 0;
        for (int j=i; j<=m; j++) {
            sum += B[j];
            bb[sum]++;
        }
    }
    ll res = 0;
    for (pii p : aa) {
        auto it = bb.find(k-p.fi);
        if (it != bb.end()) {
            res += p.se*ll(it->se);
            bb.erase(it);
        }
    }
    printf("%lld\n", res);
    return 0;
}