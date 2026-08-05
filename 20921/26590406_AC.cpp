#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    vector<int> v(n+5, 0);
    int i=1;
    for (; i<=n&&k; i++) {
        int sub = -1;
        int seat;
        for (int j=1; j<=n; j++) {
            if (v[j]==0) {
                ++sub;
                seat = j;
                if (k-sub==0) break;
            }
        }
        k -= sub;
        v[seat] = i;
    }
    for (; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (v[j]==0) {
                v[j] = i;
                break;
            }
        }
    }
    for (int i=1; i<=n; i++) cout<<v[i]<<' ';
    cout<<'\n';
    return 0;
}