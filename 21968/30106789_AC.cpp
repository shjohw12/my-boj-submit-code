#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using ull = unsigned long long;

ull pw[45] = {1};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=40; i++) {
        pw[i] = pw[i-1]*3;
    }

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        ull res = 0;
        while (n) {
            res += pw[__lg(n)];
            n ^= 1LL<<__lg(n);
        }
        cout<<res<<'\n';
    }
    return 0;
}