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
    int ale=1, ari=n, ble=1, bri=n;
    while (ale<ari) {
        int amid = ale+ari>>1;
        int bmid = ble+bri>>1;
        cout<<"? A "<<amid<<endl;
        int a; cin>>a;
        cout<<"? B "<<bmid<<endl;
        int b; cin>>b;
        if (a==b) {
            cout<<"! "<<a<<endl;
            return 0;
        }
        if (a<b) {
            ale=amid+1;
            bri=bmid;
        }
        else {
            ari=amid;
            ble=bmid+1;
        }
    }
    cout<<"? A "<<ale<<endl;
    int a; cin>>a;
    cout<<"? B "<<ble<<endl;
    int b; cin>>b;
    cout<<"! "<<min(a,b)<<endl;
    return 0;
}