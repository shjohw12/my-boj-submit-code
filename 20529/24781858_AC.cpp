#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        string s;
        vector<int> Cnt(16, 0);
        for (int i=1; i<=n; i++) {
            cin>>s;
            int t = 0;
            if (s[0] == 'E') t += 1;
            if (s[1] == 'N') t += 1<<1;
            if (s[2] == 'F') t += 1<<2;
            if (s[3] == 'P') t += 1<<3;
            Cnt[t]++;
        }
        int res = 100;
        for (int i=0; i<16; i++) {
            if (!Cnt[i]) continue;
            for (int j=0; j<16; j++) {
                if (!Cnt[j] || (Cnt[j] == 1 && i==j)) continue;
                for (int k=0; k<16; k++) {
                    if (!Cnt[k] || (Cnt[k] == 1 && i==k) || (Cnt[k] == 1 && j==k) || (Cnt[k] == 2 && i==k && j==k)) continue;
                    int cur = 0;
                    for (int it=0; it<4; it++) {
                        int a = i & 1LL<<it;
                        int b = j & 1LL<<it;
                        int c = k & 1LL<<it;
                        if (a != b) cur++;
                        if (a != c) cur++;
                        if (b != c) cur++;
                    }
                    res = min(res, cur);
                }
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}