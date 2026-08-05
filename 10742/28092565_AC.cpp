#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[300300];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) cin>>A[i];

    double le=1, ri=1000000;
    for (int tt=100; tt; tt--) {
        double mid = (le+ri)/2;

        bool yes = 0;

        double psum = 0, psumk = 0, mpsumk = 0;


        for (int i=1; i<=k; i++) psum += A[i]-mid;

        if (psum > 0) {
            yes = 1;
        }

        for (int i=k+1; i<=n&&yes==0; i++) {
            psum += A[i]-mid;
            psumk += A[i-k]-mid;
            mpsumk = min(mpsumk, psumk);
            if (psum - mpsumk > 0) {
                yes = 1;
            }
        }

        if (yes) le=mid;
        else ri=mid;
    }

    cout<<le<<'\n';

    return 0;
}