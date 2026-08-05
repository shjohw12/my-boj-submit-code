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
    string s; cin>>s;
    string res;
    for (auto i : s) {
        if (i == 'J' || i == 'A' || i == 'V') continue;
        res.push_back(i);
    }

    if (sz(res) == 0) {
        cout<<"nojava"<<'\n';
    }
    else {
        cout<<res<<'\n';
    }


    return 0;
}