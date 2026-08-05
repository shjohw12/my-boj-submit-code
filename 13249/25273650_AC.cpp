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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[15];
    for (int i=0; i<n; i++) cin>>A[i];
    sort(A, A+n);
    int t; cin>>t;
    int res = 0;
    for (int i=0; i<1<<n; i++) {
        for (int j=0; j<n-1; j++) {
            if (i & (1LL<<j)) continue;
            for (int k=j+1; k<n; k++) {
                if (i & (1LL<<k)) {
                    if (A[k]-A[j] <= 2*t) res++;
                }
            }
        }
    }
    cout<<res/(double(1<<n))<<'\n';
    return 0;
}