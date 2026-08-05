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
    if (n <= 20) {
        vector<int> v;
        for (int i=1; i<=n; i++) {
            cout<<"? A "<<i<<endl;
            int a; cin>>a; v.pb(a);
            cout<<"? B "<<i<<endl;
            int b; cin>>b; v.pb(b);
        }
        sort(all(v));
        cout<<"! "<<v[n-1]<<endl;
        return 0;
    }
    int Ap=n, Bp=1;
    int lg = 31 - __builtin_clz(n);
    int len = 1<<(lg-1);
    int cnt = 20;
    vector<int> res;
    bool left;
    bool flag;
    while (cnt--) {
        cout<<"? A "<<Ap<<endl;
        int a; cin>>a;
        cout<<"? B "<<Bp<<endl;
        int b; cin>>b;
        if (a==b) {
            cout<<"! "<<a<<endl;
            return 0;
        }
        else {
            if (len==1) {
                res.pb(a);
                res.pb(b);
            }
            else if (len==0) {
                if (a > b) {
                    if (left) {
                        res.clear();
                        res.pb(a);
                        res.pb(b);
                    }
                    else {
                        res.pb(a);
                        res.pb(b);
                    }
                }
                else {
                    if (!left) {
                        res.clear();
                        res.pb(a);
                        res.pb(b);
                    }
                    else {
                        res.pb(a);
                        res.pb(b);
                    }
                }
                break;
            }
            if (a > b) {
                if (len==1) left = true;
                Ap -= len;
                Bp += len;
            }
            else {
                if (len==1) left = false;
                Ap += len;
                Bp -= len;
            }
        }
        len/=2;
    }
    sort(all(res));
    cout<<"! "<<(sz(res)==2 ? res[0] : res[1])<<endl;
    return 0;
}