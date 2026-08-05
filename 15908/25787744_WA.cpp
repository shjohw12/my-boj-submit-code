#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    int P[100100];
    for (int i=1; i<=n; i++) cin>>P[i];
    int pmax[100100];
    pmax[0] = 0;
    for (int i=1; i<=n; i++) {
        pmax[i] = max(pmax[i-1], P[i]);
    }
    int le=0, ri=100000, res;
    while (le<=ri) {
        int mid = le+ri>>1;
        vector<int> ssum(n+5, 0);
        set<int> s;
        s.insert(n+1);
        for (int i=n; i>=1; i--) {
            auto it = s.lower_bound(i+A[i]+1);
            if (it != s.end()) {
                int cnt = ssum[i+1] - ssum[*it];
                if (cnt >= *it - (i+A[i]+1)) {
                    s.insert(i);
                }
            }
            ssum[i] = ssum[i+1];
            if (P[i] <= mid) ssum[i]++;
        }
        if (pmax[*s.begin()-1] <= mid) {
            res = mid;
            ri = mid-1;
        }
        else {
            le = mid+1;
        }
    }
    cout<<res<<'\n';
    return 0;
}