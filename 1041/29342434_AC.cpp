#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;

    if (n == 1) {
        vector<int> v(6);
        for (int i=0; i<6; i++) cin>>v[i];
        sort(all(v));
        cout<<accumulate(all(v), 0LL) - v.back()<<'\n';
        return 0;
    }

    vector<vector<int>> v(3, vector<int>(2));
    cin>>v[0][0]>>v[1][0]>>v[2][0]>>v[2][1]>>v[1][1]>>v[0][1];
    sort(all(v[0]));
    sort(all(v[1]));
    sort(all(v[2]));
    sort(all(v));

    if (n == 2) {
        cout<<4*(v[0][0] + v[1][0] + v[2][0] + v[0][0] + v[1][0])<<'\n';
        return 0;
    }

    int res = 4*(v[0][0] + v[1][0] + v[2][0]);
    res += 4*(2*n-3)*(v[0][0] + v[1][0]);
    res += ( (n-2)*(n-2)+4*(n-1)*(n-2) )*v[0][0];


    cout<<res<<'\n';
    return 0;
}