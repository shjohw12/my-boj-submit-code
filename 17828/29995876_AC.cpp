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

    int n,x; cin>>n>>x;

    if (x < n || x > 26*n) {
        cout<<'!'<<'\n';
        return 0;
    }

    string res;

    while (n) {
        if (n * 26 == x) {
            res.push_back('Z');
            x -= 26;
        }
        else if ((n-1)*26 + 1 >= x) {
            res.push_back('A');
            x -= 1;
        }
        else {
            res.push_back('A' + (x - (n-1) * 26) - 1);
            x -= (x - (n-1) * 26);
        }
        --n;
    }

    cout<<res<<'\n';


    return 0;
}