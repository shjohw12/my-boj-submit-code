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

void f(list<int> &li, list<int>::iterator it, int k) {
    auto iit = it;
    advance(iit, -(1<<k));
    li.splice(li.begin(), li, iit, it);
    if (k==0) return;
    it = li.begin();
    advance(it, 1<<k);
    f(li, it, k>>1);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    int k = 31 - __builtin_clz(n-1);
    list<int> li(n);
    for (auto &i : li) cin>>i;
    list<int> init(n);
    iota(all(init), 1);
    for (int i=1; i<=k; i++) {
        for (int j=1; j<=k; j++) {
            list<int> t = init;
            f(t, t.end(), i);
            f(t, t.end(), j);
            if (t == li) {
                cout<<i<<' '<<j<<'\n';
                return 0;
            }
        }
    }
    assert(0);
    return 0;
}