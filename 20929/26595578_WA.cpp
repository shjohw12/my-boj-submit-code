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
    int n; cin>>n;
    int Ap=n, Bp=1;
    int len = n/2+1;
    int res = 1e9;
    while (len) {
        cout<<"? A "<<Ap<<endl;
        int a; cin>>a;
        cout<<"? B "<<Bp<<endl;
        int b; cin>>b;
        if (a==b) {
            cout<<"! "<<a<<endl;
            return 0;
        }
        else {
            res = min(a,b);
            if (a > b) {
                Ap -= len;
                Bp += len;
            }
            else {
                Ap += len;
                Bp -= len;
            }
        }
        len/=2;
    }
    cout<<"! "<<res<<endl;
    return 0;
}