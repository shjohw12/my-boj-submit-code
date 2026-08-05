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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1001001];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    deque<int> dq;
    dq.pb(A[n]); dq.pb(A[1]);
    int res = A[n]-A[1];
    int lp=2, rp=n-1;
    bool rmax = true;
    while (lp<=rp) {
        if (lp==rp) {
            res += max(abs(dq.back()-A[lp]), abs(dq.front()-A[lp]));
            break;
        }
        if (rmax) {
            res += A[rp]-dq.back();
            dq.pb(A[rp--]);
            res += dq.front()-A[lp];
            dq.push_front(A[lp++]);
        }
        else {
            res += dq.back()-A[lp];
            dq.pb(A[lp++]);
            res += A[rp]-dq.front();
            dq.push_front(A[rp--]);
        }
        rmax = !rmax;
    }
    cout<<res<<'\n';
    return 0;
}