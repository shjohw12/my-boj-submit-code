#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m, S, x1, x2; cin>>m>>S>>x1>>x2;
    int a,c;
    for (int i=0; i<m; i++) {
        if ( (x1-x2+m)%m == (i*S-i*x1+m*m)%m ) {
            a=i;
            c=(x1-a*S+m*m)%m;
            break;
        }
    }
    cout<<a<<' '<<c<<'\n';
    return 0;
}