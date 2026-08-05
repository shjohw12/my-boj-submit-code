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

    int here = -1;
    int a,b,c,d,e; cin>>a>>b>>c>>d>>e;
    for (int le=0,ri=100000; le<=ri;) {
        int mid = (le+ri)/2;
        int A=a,B=b,C=c,D=d,E=e;
        if (A<mid) {
            B -= mid-A;
        }
        if (E<mid) {
            D -= mid-E;
        }
        if (B<0 || D<0 || (B+D) < (mid-C)) {
            ri = mid-1;
        }
        else {
            here = mid;
            le = mid+1;
        }
    }

    assert(~here);
    cout<<here<<'\n';

    return 0;
}