#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[10010],B[10010];
    for (int i=1; i<=n; i++) cin>>A[i];
    memcpy(B+1, A+1, sizeof(int)*n);
    vector<pii> res;
    bool flag = true;
    for (int i=1; i<=n&&flag; i++) {
        if (A[i]==i) continue;
        if (zmrl(res)==2) {
            flag = false;
            break;
        }
        for (int j=i+1; j<=n; j++) {
            if (A[j]==i) {
                reverse(A+i, A+j+1);
                res.pb({i,j});
                break;
            }
            if (j==n) {
                flag = false;
            }
        }
    }
    if (flag) {
        while (zmrl(res)<2) res.pb({1,1});
        for (auto &cur: res) {
            cout<<cur.fi<<' '<<cur.se;
            cout<<'\n';
        }
        return 0;
    }
    res.clear();
    for (int i=n; i>=1; i--) {
        if (B[i]==i) continue;
        for (int j=i-1;; j--) {
            if (B[j]==i) {
                reverse(B+j, B+i+1);
                res.pb({j,i});
                break;
            }
        }
    }
    for (auto &cur: res) {
        cout<<cur.fi<<' '<<cur.se;
        cout<<'\n';
    }
    return 0;
}