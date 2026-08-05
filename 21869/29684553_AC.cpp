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

    int n; cin>>n;

    cout<<(n == 1 ? 1 : 2*n-2)<<'\n';
    for (int i=1; i<=n; i++) cout<<1<<' '<<i<<'\n';
    for (int i=2; i<=n-1; i++) cout<<n<<' '<<i<<'\n';


    return 0;
}