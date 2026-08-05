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

int p[200200];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[100100], B[200200];
    cin>>(A+1);
    int n = strlen(A+1);
    memset(B, '.', sizeof(char)*(2*n+5));
    for (int i=1; i<=n; i++) {
        B[2*i] = A[i];
    }
    int r=-1, k=-1, res=1;
    for (int i=1; i<=2*n+1; i++) {
        if (i<=r) p[i]=min(r-i, p[2*k-i]);
        while (i-p[i]-1>=1 && i+p[i]+1<=2*n+1 && B[i-p[i]-1] == B[i+p[i]+1]) p[i]++;
        if (r<i+p[i]) {
            r=i+p[i];
            k=i;
        }
        res=max(res, 2*p[i]+1);
    }
    cout<<res/2<<'\n';

    return 0;
}