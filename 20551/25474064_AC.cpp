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
    int n,m; cin>>n>>m;
    int A[200200];
    for (int i=0; i<n; i++) cin>>A[i];
    sort(A, A+n);
    while (m--) {
        int a; cin>>a;
        int idx = lower_bound(A, A+n, a) - A;
        if (idx < n && A[idx] == a) {
            cout<<idx<<'\n';
        }
        else {
            cout<<-1<<'\n';
        }
    }
    return 0;
}