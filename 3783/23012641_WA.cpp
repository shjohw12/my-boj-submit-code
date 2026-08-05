#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1LL*10*10*10*10*10*10*10*10*10*10;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        double n; cin>>n;
        double le = 1, ri = n;
        for (int i=0; i<=500; i++) {
            double mid = (le+ri)/2;
            if (mid*mid*mid >= n) ri = mid;
            else le = mid;
        }
        ri = trunc(ri*N)/N;
        cout << fixed << setprecision(10) << ri << '\n';
    }
    return 0;
}