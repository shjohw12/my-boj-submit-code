#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int A[1001000], block[1010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    m+=k;
    int sq = sqrt(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        block[i/sq] += A[i];
    }
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        if (a==1) {
            int dif = c - A[b];
            A[b] = c;
            block[b/sq] += dif;
            continue;
        }
        int res = 0;
        while (b % sq != 0 && b <= c) res += A[b++];
        while (c % sq != sq -1 && b <= c) res += A[c--];
        while (b <= c) {
            res += block[b/sq];
            b+=sq;
        }
        cout << res << '\n';
    }
    return 0;
}