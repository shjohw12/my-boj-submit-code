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
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    int sum = accumulate(all(v), 0LL);

    if (sum % 3) {
        cout<<"NO"<<'\n';
        return 0;
    }

    int c1 = count(all(v), 1);
    int c2 = 0;
    int c3 = 0;

    for (auto i : v) {
        if (i % 3 == 2) {
            ++c2;
        }
        else if (i % 3 == 1 && i > 3) {
            ++c3;
        }
    }

    c1 -= c2;

    cout<<(c3 * 2 >= c1 ? "YES" : "NO")<<'\n';

    return 0;
}