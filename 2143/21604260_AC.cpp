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
vector <int> aa, bb;
int main() {
    int k,n,m; scanf("%d%d",&k,&n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    scanf("%d", &m);
    for (int i=1; i<=m; i++) scanf("%d", B+i);
    for (int i=1; i<=n; i++) {
        int sum = 0;
        for (int j=i; j<=n; j++) {
            sum += A[j];
            aa.pb(sum);
        }
    }
    for (int i=1; i<=m; i++) {
        int sum = 0;
        for (int j=i; j<=m; j++) {
            sum += B[j];
            bb.pb(sum);
        }
    }
    sort(aa.begin(), aa.end());
    sort(bb.begin(), bb.end());
    ll res = 0;
    int lp = 0, rp = bb.size() - 1;
    while (lp < aa.size() && rp >= 0) {
        if (aa[lp] + bb[rp] == k) {
            ll cnt1 = 1, cnt2 = 1;
            while (lp + 1 < aa.size() && aa[lp+1] == aa[lp]) {
                lp++;
                cnt1++;
            }
            while (rp - 1 >= 0 && bb[rp-1] == bb[rp]) {
                rp--;
                cnt2++;
            }
            res += cnt1*cnt2;
            lp++;
        }
        else if (aa[lp] + bb[rp] < k) lp++;
        else rp--;
    }
    printf("%lld\n", res);
    return 0;
}