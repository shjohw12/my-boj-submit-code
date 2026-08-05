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
    if (n==1) {
        cout<<"? A "<<1<<endl;
        int a; cin>>a;
        cout<<"? B "<<1<<endl;
        int b; cin>>b;
        cout<<"! "<<min(a,b)<<endl;
        return 0;
    }
    int ap=n, bp=1;
    int len = n/2;
    vector<int> A(n+5, 0), B(n+5, 0);
    vector<int> v;
    int cnt = 0;
    while (1) {
        cout<<"? A "<<ap<<endl;
        cin>>A[ap];
        cout<<"? B "<<bp<<endl;
        cnt += 2;
        assert(cnt <= 40);
        cin>>B[bp];
        if (A[ap]==B[bp]) {
            cout<<"! "<<A[ap]<<endl;
            return 0;
        }
        if (A[ap] > B[bp]) {
            if (len==0) {
                v.pb(A[ap]); v.pb(B[bp]);
                if (A[ap-1]) {
                    v.pb(A[ap-1]);
                    v.pb(B[bp+1]);
                }
                break;
            }
            ap -= len;
            bp += len;
        }
        else {
            if (len==0) {
                v.pb(A[ap]); v.pb(B[bp]);
                if (A[ap+1]) {
                    v.pb(A[ap+1]);
                    v.pb(B[bp-1]);
                }
                break;
            }
            ap += len;
            bp -= len;
        }
        len/=2;
    }
    sort(all(v));
    for (auto &i : v) assert(i);
    cout<<"! "<<v[sz(v)/2-1]<<endl;
    return 0;
}