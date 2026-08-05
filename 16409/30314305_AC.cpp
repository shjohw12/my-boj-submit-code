#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 10010010;

struct Mbs {
    int A[N+5];
    Mbs() {
        A[1] = 1;
        for (int i=1; i<=N; i++) {
            for (int j=i<<1; j<=N; j+=i) A[j] -= A[i];
        }
    }
    int operator[](int idx) {
        return A[idx];
    }
} mbs;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int a,b,c,d; cin>>a>>b>>c>>d;

    ll res = 0;

    for (int g=1; g<=min(b,d); g++) {
        res += ll(mbs[g]) * (b/g - (a-1)/g) * (d/g - (c-1)/g);
    }

    cout<<res<<'\n';


    return 0;
}