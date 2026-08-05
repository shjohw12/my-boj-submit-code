#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[100100][3];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        --a;
        for (int j=0; j<3; j++) {
            A[i][j] = A[i-1][j];
        }
        A[i][a]++;
    }

    while (q--) {
        int a,b; cin>>a>>b;
        for (int i=0; i<3; i++) {
            cout<<A[b][i] - A[a-1][i]<<' ';
        }
        cout<<'\n';
    }


    return 0;
}