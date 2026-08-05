#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[1010];
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    if (A[1] != 1) {
        cout << 1 << '\n';
        return 0;
    }
    int ri = 1;
    for (int i=2; i<=n; i++) {
        if (A[i] + 1 > ri + 1) {
            cout << ri+1 << '\n';
            return 0;
        }
        ri += A[i];
    }
    cout << ri+1 << '\n';
    return 0;
}