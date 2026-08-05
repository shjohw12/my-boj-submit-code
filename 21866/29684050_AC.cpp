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

    vector<int> v(9);
    for (auto &i : v) cin>>i;
    if (accumulate(all(v), 0LL) < 100) {
        cout<<"none"<<'\n';
        return 0;
    }
    for (int i=0; i<9; i++) {
        if (v[i] > (i+2)/2 * 100) {
            cout<<"hacker"<<'\n';
            return 0;
        }
    }

    cout<<"draw"<<'\n';

    return 0;
}