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
    int n,m,k;; cin>>n>>k>>m;
    for (int i=0;; i++) {
        int cur = k%(n-i);
        if (!cur) cur = n-i;
        if (cur == m) {
            cout << i+1 << '\n';
            return 0;
        }
        if (m > cur) m -= cur;
        else m += n-i-cur;
    }
    return 0;
}