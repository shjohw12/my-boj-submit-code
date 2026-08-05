#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> A(n);
    for (auto &[i,j] : A) cin>>i>>j;

    int sum = 0;
    int mx = 0;
    bool chk = 0;

    for (int i=0; i<n; i++) {
        auto [x,p] = A[i];
        if (sum <= x) {
            sum += p;
            mx = max(mx, p);
        }
        else {
            if (chk) {
                cout<<"Zzz"<<'\n';
                return 0;
            }
            chk = 1;
            if (p > mx) {
                continue;
            }
            sum -= mx;
            if (sum > x) {
                sum += mx;
                continue;
            }
            else {
                sum += p;
            }
        }
    }

    cout<<"Kkeo-eok"<<'\n';

    return 0;
}