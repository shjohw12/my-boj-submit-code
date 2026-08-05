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

    int n,m,k; cin>>n>>m>>k;
    if (m == 0) {
        string res(k, '0');
        cout<<res<<'\n';
        return 0;
    }
    vector<int> v(k);
    for (auto &i : v) cin>>i;

    vector<int> here;
    for (int le=1, ri=n; le<=ri;) {
        int mid = (le+ri)/2;
        vector<int> u(1, 1);
        int last = v[0];
        int cnt = m-1;
        for (int i=1; i<k&&cnt; i++) {
            if (v[i] - last >= mid) {
                --cnt;
                last = v[i];
                u.push_back(1);
            }
            else u.push_back(0);
        }
        if (cnt == 0) {
            while (sz(u) < k) u.push_back(0);
            here = u;
            le = mid+1;
        }
        else {
            ri = mid-1;
        }
    }

    for (auto i : here) cout<<i;
    cout<<'\n';


    return 0;
}