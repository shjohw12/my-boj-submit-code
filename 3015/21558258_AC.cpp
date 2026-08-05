#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 5e5+5;

int A[N];

ll f(int le, int ri) {
    if (le == ri) return 0;
    if (ri-le == 1) return 1;
    int mid = (le+ri)/2;
    ll ret = f(le, mid) + f(mid+1, ri);
    int prev = 0;
    vector <int> lv, rv;
    ll left = 0, right = 0;
    for (int i=mid; i>=le; i--) {
        if (A[i] >= prev) {
            lv.pb(prev=A[i]);
        }
    }
    prev = 0;
    for (int i=mid+1; i<=ri; i++) {
        if (A[i] >= prev) {
            auto lit = lower_bound(lv.begin(), lv.end(), prev);
            if (lit == lv.end()) break;
            auto rit = upper_bound(lv.begin(), lv.end(), prev=A[i]);
            if (rit == lv.end()) rit--;
            ret += rit-lit+1;
        }
    }
    return ret;
}

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    printf("%lld\n", f(1, n));
    return 0;
}