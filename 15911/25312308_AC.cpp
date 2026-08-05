#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int big=0, same=0;
    double A[500500];
    for (int i=1; i<=n; i++) {
        double a; cin>>a;
        if (a==0.5) ++same;
        else if (a>0.5) ++big;
        A[i]=a;
    }
    cout<<(same ? "SAME" : (big&1 ? "ALIVE" : "DEAD"))<<'\n';
    while (m--) {
        int idx; double a; cin>>idx>>a;
        if (A[idx]==0.5) --same;
        else if (A[idx]>0.5) --big;
        if (a==0.5) ++same;
        else if (a>0.5) ++big;
        A[idx]=a;
        cout<<(same ? "SAME" : (big&1 ? "ALIVE" : "DEAD"))<<'\n';
    }
    return 0;
}