#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 3e6;

int A[N+5],B[N+5],C[N+5],D[N+5];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        A[a]++;
    }
    for (int i=1; i<=N; i++) {
        for (int j=i; j<=N; j+=i) B[i]+=A[j];
    }
    for (int i=1; i<=N; i++) {
        C[i] = B[i]*(B[i]-1)/2;
    }
    for (int i=N; i>=1; i--) {
        D[i] = C[i];
        for (int j=i<<1; j<=N; j+=i) D[i]-=D[j];
    }
    cout << D[1] << '\n';
    return 0;
}