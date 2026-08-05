#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

char A[1000100];
int p[1000100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>(A+1);
    int n = strlen(A+1);
    reverse(A+1, A+n+1);
    int m; cin>>m;
    int k=-1, r=-1;
    p[1]=n;
    for (int i=2; i<=n; i++) {
        if (i<=r) p[i]=min(r-i+1, p[i-k+1]);
        while (i+p[i]<=n && A[i+p[i]] == A[p[i]+1]) p[i]++;
        if (r<i+p[i]-1) {
            r=i+p[i]-1;
            k=i;
        }
    }
    while (m--) {
        int a; cin>>a;
        cout<<p[n+1-a]<<'\n';
    }
    return 0;
}