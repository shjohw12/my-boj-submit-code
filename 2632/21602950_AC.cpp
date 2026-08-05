#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e6+5;

int A[1005], B[1005], aa[N], bb[N];

int main() {
    int k,n,m; scanf("%d%d%d",&k,&n,&m);
    for (int i=0; i<n; i++) scanf("%d", A+i);
    for (int i=0; i<m; i++) scanf("%d", B+i);
    aa[0] = bb[0] = 1;
    for (int i=0; i<n; i++) {
        int tmp = 0;
        for (int j=0; j<n-1; j++) {
            tmp += A[(i+j)%n];
            aa[tmp]++;
        }
        if (i==n-1) {
            tmp += (n==1) ? A[0] : A[n-2];
            aa[tmp] = 1;
        }
    }
    for (int i=0; i<m; i++) {
        int tmp = 0;
        for (int j=0; j<m-1; j++) {
            tmp += B[(i+j)%m];
            bb[tmp]++;
        }
        if (i==m-1) {
            tmp += (m==1) ? B[0] : B[m-2];
            bb[tmp] = 1;
        }
    }
    ll res = 0;
    for (int i=0; i<=k; i++) {
        res += aa[i]*bb[k-i];
    }
    printf("%lld\n", res);
    return 0;
}