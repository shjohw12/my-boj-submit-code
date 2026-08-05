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
    ios_base::sync_with_stdio(0); cin.tie(0);
    char a,b,c,d; cin>>a>>b>>c>>d;
    a = a=='E' ? 'I' : 'E';
    b = b=='S' ? 'N' : 'S';
    c = c=='T' ? 'F' : 'T';
    d = d=='J' ? 'P' : 'J';
    cout<<a<<b<<c<<d<<'\n';
    return 0;
}