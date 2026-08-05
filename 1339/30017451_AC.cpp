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

    int n; cin>>n;
    vector<string> v(n);

    vector<char> zip;

    for (auto &i : v) {
        cin>>i;
        for (auto j : i) {
            zip.push_back(j);
        }
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    vector<int> pe(sz(zip));
    iota(all(pe), 0);

    int res = 0;

    do {
        int cur = 0;
        for (auto &i : v) {
            int val = 0;
            for (auto j : i) {
                int idx = lower_bound(all(zip), j) - zip.begin();
                int x = 9 - pe[idx];
                val = val*10 + x;
            }
            cur += val;
        }
        res = max(res, cur);
    } while (next_permutation(all(pe)));



    cout<<res<<'\n';


    return 0;
}