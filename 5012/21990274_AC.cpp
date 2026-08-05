#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
const int N = 1e5;

int tree[N*2+5][2], A[N+5], small[N+5], big[N+5];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        tree[N+A[i]-1][1] = ++tree[N+A[i]-1][0];
    }
    for (int i=N-1; i>0; i--) {
        tree[i][1] = tree[i][0] = tree[i*2][0] + tree[i*2+1][0];
    }
    for (int i=1; i<=n; i++) {
        int le = N, ri = N+A[i]-2;
        for (; le<=ri; le/=2, ri/=2) {
            if (le&1) {
                big[i] += tree[le][0];
                le++;
            }
            if (!(ri&1)) {
                big[i] += tree[ri][0];
                ri--;
            }
        }
        for (le=N+A[i]-1; le>0; le/=2) {
            tree[le][0]--;
        }
    }
    for (int i=n; i>=1; i--) {
        int le = N+A[i], ri = n+N-1;
        for (; le<=ri; le/=2, ri/=2) {
            if (le&1) {
                small[i] += tree[le][1];
                le++;
            }
            if (!(ri&1)) {
                small[i] += tree[ri][1];
                ri--;
            }
        }
        for (le=N+A[i]-1; le>0; le/=2) {
            tree[le][1]--;
        }
    }
    int res = 0;
    for (int i=2; i<n; i++) res += big[i]*small[i];
    cout << res << '\n';
    return 0;
}