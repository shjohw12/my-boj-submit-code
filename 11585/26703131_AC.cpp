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

char A[2002002], B[1001001];
int fail[1001001];

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    memcpy(A+n+1, A+1, sizeof(char)*n);
    for (int i=1; i<=n; i++) cin>>B[i];
    for (int i=2, j=1; i<=n; i++) {
        while (j>1 && B[i] != B[j]) j = fail[j-1] + 1;
        if (B[i] == B[j]) fail[i] = j++;
    }
    int cnt = 0;
    for (int i=1,j=1; i<2*n; i++) {
        while (j>1 && A[i] != B[j]) j = fail[j-1] + 1;
        if (A[i] == B[j]) {
            if (j==n) {
                ++cnt;
                j = fail[j] + 1;
            }
            else j++;
        }
    }
    int g = gcd(cnt, n);
    cout<<cnt/g<<'/'<<n/g<<'\n';
    return 0;
}