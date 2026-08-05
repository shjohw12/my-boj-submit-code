#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,a,b; cin>>n>>a>>b;
    vector<int> A(a), B(b);
    for (auto &i : A) cin>>i;
    for (auto &i : B) cin>>i;
    sort(all(A));

    int res = 0;

    if (n & 1) {
        --n;
        res = A.back(); A.pop_back();
    }

    while (sz(A) >= 2) {
        int x = A.back(); A.pop_back();
        x += A.back(); A.pop_back();
        B.push_back(x);
    }

    sort(all(B));

    while (n >= 2) {
        res += B.back(); B.pop_back();
        n -= 2;
    }

    cout<<res<<'\n';

    return 0;
}