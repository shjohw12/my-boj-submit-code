#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        vector<int> res(5);
        int r = n % 60;
        if (r <= 35) {
            res[0] = n / 60;
            n -= res[0] * 60;
            r = n % 10;
            if (r <= 5) res[1] = n / 10;
            else res[1] = (n + 9) / 10;
            n -= res[1] * 10;
            if (n >= 0) res[3] = n;
            else res[4] = -n;
        }
        else {
            res[0] = (n + 59) / 60;
            n -= res[0] * 60;
            n = abs(n);
            r = n % 10;
            if (r <= 5) res[2] = n / 10;
            else res[2] = (n + 9) / 10;
            n -= res[2] * 10;
            if (n >= 0) res[4] = n;
            else res[3] = -n;
        }
        for (int i=0; i<5; i++) cout<<res[i]<<' ';
        cout<<'\n';
    }
    return 0;
}