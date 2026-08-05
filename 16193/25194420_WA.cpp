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
    int lp=2, rp=n-2, res = A[n]+A[n-1]-2*A[1];
    dq.pb(A[n-1]); dq.pb(A[1]); dq.pb(A[n]);
    bool small = true;
    while (lp<=rp) {
        if (lp==rp) {
            res += A[lp]-dq.back();
            break;
        }
        if (small) {
            res += dq.back()-A[lp];
            dq.pb(A[lp++]);
            res += dq.front()-A[lp];
            dq.push_front(A[lp++]);
        }
        else {
            res += A[rp]-dq.back();
            dq.pb(A[rp--]);
            res += A[rp]-dq.front();
            dq.push_front(A[rp--]);
        }
        small = !small;
    }
    dq.clear();
    int tmp = res;
    lp=3, rp=n-1, res = 2*A[n]-A[1]-A[2];
    dq.pb(A[2]); dq.pb(A[n]); dq.pb(A[1]);
    small = false;
    while (lp<=rp) {
        if (lp==rp) {
            res += dq.back()-A[lp];
            break;
        }
        if (small) {
            res += dq.back()-A[lp];
            dq.pb(A[lp++]);
            res += dq.front()-A[lp];
            dq.push_front(A[lp++]);
        }
        else {
            res += A[rp]-dq.back();
            dq.pb(A[rp--]);
            res += A[rp]-dq.front();
            dq.push_front(A[rp--]);
        }
        small = !small;
    }
    res = max(res, tmp);
    cout<<res<<'\n';
    return 0;
}