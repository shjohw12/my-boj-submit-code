#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[100100];
int s[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    A[n+1] = inf;
    for (int i=1; i<=n; i++) {
        s[i] = s[i-1] + (A[i] > A[i+1]);
    }

    int q; cin>>q;
    while (q--) {
        int a,b; cin>>a>>b;
        if (a==b) {
            cout<<0<<'\n';
            continue;
        }
        cout<<s[b-1]-s[a-1]<<'\n';
    }

    return 0;
}