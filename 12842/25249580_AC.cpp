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
    int n,s; cin>>n>>s;
    n-=s;
    int m; cin>>m;
    int A[100100];
    for (int i=1; i<=m; i++) cin>>A[i];
    int le=0, ri=1000*n, x=-1;
    while (le<=ri) {
        int mid=le+ri>>1;
        int cnt = 0;
        for (int i=1; i<=m; i++) {
            cnt += mid/A[i]+1;
        }
        if (cnt < n) {
            le=mid+1;
            x=mid;
        }
        else {
            ri=mid-1;
        }
    }
    if (x>=0) {
        for (int i=1; i<=m; i++) {
            n -= x/A[i]+1;
        }
    }
    for (int i=x+1;; i++) {
        for (int j=1; j<=m; j++) {
            if (i%A[j]==0) --n;
            if (n==0) {
                cout<<j<<'\n';
                return 0;
            }
        }

    }
    return 0;
}