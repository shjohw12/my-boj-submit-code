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

    string s;
    for (int tc=1;;tc++) {
        cin>>s;
        if (s[0] == '-') break;
        int open = 0, close = 0;
        for (auto i : s) {
            if (i == '{') {
                ++open;
            }
            else {
                if (open) open--;
                else ++close;
            }
        }
        int res = open / 2 + close / 2 + (open & 1 ? 2 : 0);
        cout<<tc<<". "<<res<<'\n';
    }


    return 0;
}