#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> res;

void f(int n) {
    int k = 1<<(__lg(n) + 1);

    for (int i=k-n; i<=n; i++) res.push_back(i);

    if (k-n-1 >= 1) f(k-n-1);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    f(n);

    reverse(all(res));


    for (auto i : res) cout<<i<<'\n';


    return 0;
}