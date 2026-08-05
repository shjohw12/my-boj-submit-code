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

    int n,k; cin>>n>>k;
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    int res = 1;
    vector<bool> chk(k);
    int cnt = 0;

    for (auto i : v) {
        --i;
        if (!chk[i]) {
            chk[i] = 1;
            ++cnt;
        }

        if (cnt == k) {
            ++res;
            cnt = 0;
            fill(all(chk), 0);
        }
    }

    cout<<res<<'\n';

    return 0;
}