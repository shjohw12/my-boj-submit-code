#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int f(int x) {
    int ret = 0;
    x++;
    int base = 1;
    for (; base<x; base*=10) {
        ret += x/(base*10)*45*base;
        int xx = x%(base*10);
        for (int i=0; xx; i++) {
            if (xx >= base) {
                ret += i*base;
                xx -= base;
            }
            else {
                ret += i*xx;
                xx = 0;
            }
        }
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b; cin>>a>>b;
    cout << f(b)-f(a-1) << '\n';
    return 0;
}