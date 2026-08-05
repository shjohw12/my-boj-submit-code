#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 1e7;

ll d1[N+5], d2[N+5];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int a,b,c,d; cin>>a>>b>>c>>d;

    for (int i=1; i<=N; i++) {
        d1[i] = ll(b/i - (a-1)/i) * (d/i - (c-1)/i);
    }

    for (int i=N; i>=1; i--) {
        d2[i] = d1[i];
        for (int j=i+i; j<=N; j+=i) {
            d2[i] -= d2[j];
        }
    }

    cout<<d2[1]<<'\n';

    return 0;
}