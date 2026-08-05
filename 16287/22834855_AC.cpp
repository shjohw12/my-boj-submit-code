#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int maxidx[400400];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int w,n; cin>>w>>n;
    int A[5050];
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            maxidx[A[i]+A[j]] = max(maxidx[A[i]+A[j]], i);
        }
    }
    bool flag = false;
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            int sub = w-A[i]-A[j];
            if (sub < 2 || sub >= 400400) continue;
            if (maxidx[sub] > j) {
                flag = true;
                break;
            }
        }
    }
    cout << (flag ? "YES" : "NO") << '\n';
    return 0;
}