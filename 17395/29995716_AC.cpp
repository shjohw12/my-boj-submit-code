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

    int x,n; cin>>x>>n;

    if (__builtin_popcountll(x) < n) {
        cout<<-1<<'\n';
        return 0;
    }

    vector<int> res;

    while (1) {
        if (n == 1) {
            res.push_back(0);
            break;
        }

        x ^= (1LL<<__lg(x));
        res.push_back(x);
        --n;
    }

    for (auto i : res) cout<<i<<' ';

    cout<<'\n';


    return 0;
}