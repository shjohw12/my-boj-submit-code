#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b; cin>>a>>b;
    int x = b-a+1;
    int res = 0;
    for (int base=1; a>=base; base*=10) {
        int r = a%(base*10);
        int cur = r/base;

        if (r) r = base*10 - r;

        int xx = x;

        if (xx > r) {
            res += cur*r;
            xx -= r;
            if (r>0) cur++;
        }
        else {
            res += xx*cur;
            xx = 0;
        }


        while (cur && xx) {
            if (xx <= base) {
                res += cur*xx;
                xx = 0;
            }
            else {
                res += cur*base;
                xx -= base;
            }
            cur++;
        }

        if (!xx) continue;
        res += 45*base*(xx/(base*10));
        xx %= base*10;
        for (int i=0; xx; i++) {
            if (xx >= base) {
                res += i*base;
                xx -= base;
            }
            else {
                res += i*xx;
                xx = 0;
            }
        }
    }
    cout << res << '\n';
    return 0;
}