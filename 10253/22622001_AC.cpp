#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int a,b; cin>>a>>b;
        while (a > 1) {
            int le = 2, ri = 1LL<<31, res;
            while (le <= ri) {
                int mid = (le+ri)/2;
                if (a*mid > b) {
                    ri = mid-1;
                    res = mid;
                }
                else le = mid+1;
            }
            int aa = a*res-b, bb = b*res;
            int g = gcd(aa, bb);
            aa /= g; bb /= g;
            a = aa; b = bb;
        }
        cout << b << '\n';
    }
    return 0;
}