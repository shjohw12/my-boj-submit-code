#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int A[300300], block[600][10001];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int sq = sqrt(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        if (++block[i/sq][A[i]] > block[i/sq][block[i/sq][0]]) {
            block[i/sq][0] = A[i];
        }
    }
    cin>>m;
    while (m--) {
        int b,c; cin>>b>>c;
        int len = c-b+1;
        map<int, int> mp;
        set<int> s;
        while (b % sq > 0 && b <= c) {
            s.insert(A[b]);
            mp[A[b++]]++;
        }
        while (c % sq < sq-1 && b <= c) {
            s.insert(A[c]);
            mp[A[c--]]++;
        }
        int le = b, ri = c;
        while (b <= c) {
            s.insert(block[b/sq][0]);
            b += sq;
        }
        while (le <= ri) {
            for (auto &i : s) mp[i] += block[le/sq][i];
            le += sq;
        }
        bool flag = false;
        for (auto &cur : mp) {
            if (cur.se > len/2) {
                cout << "yes " << cur.fi << '\n';
                flag = true;
                break;
            }
        }
        if (!flag) cout << "no" << '\n';
    }
    return 0;
}