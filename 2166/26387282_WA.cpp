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
using pd = pair<double,double>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pd operator+(pd p1, pd p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pd operator-(pd p1, pd p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
double det(pd p1, pd p2) { return p1.x*p2.y - p1.y*p2.x; }


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n;
    pi A[10010];
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    double res = 0;
    for (int i=2; i<n; i++) {
        res += det(A[i]-A[1], A[i+1]-A[1]) / 2;
    }
    cout<<abs(res)<<'\n';
    return 0;
}