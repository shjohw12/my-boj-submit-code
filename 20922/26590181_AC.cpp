#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    int A[200100];
    A[0] = 0;
    for (int i=1; i<=n; i++) cin>>A[i];
    int le=1, ri=n, res;
    while (le<=ri) {
        int mid = le+ri>>1;
        vector<int> Cnt(100100, 0);
        int cnt = 0;
        for (int i=0; i<mid; i++) {
            if (++Cnt[A[i]] == k+1) ++cnt;
        }
        int lp=0, rp=mid-1;
        bool yes = false;
        while (1) {
            if (rp==n) break;
            if (Cnt[A[rp+1]] == k) ++cnt;
            ++Cnt[A[rp+1]];
            ++rp;
            if (Cnt[A[lp]] == k+1) --cnt;
            --Cnt[A[lp]];
            ++lp;
            if (!cnt) {
                yes = true;
                break;
            }
        }
        if (yes) {
            res=mid;
            le=mid+1;
        }
        else {
            ri=mid-1;
        }
    }
    cout<<res<<'\n';
    return 0;
}