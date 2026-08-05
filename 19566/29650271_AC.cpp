#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[200200];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        A[i] += A[i-1];
    }
    int res = 0;
    map<int,int> ma;
    ma[0] = 1;
    for (int i=1; i<=n; i++) {
        res += ma[A[i] - k*i]++;
    }
    cout<<res<<'\n';

    return 0;
}