#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s; cin>>s;
    for (auto i : s) {
        int cur = i;
        int cnt = 0;
        while (cur) {
            cnt += cur%10;
            cur /= 10;
        }
        while (cnt--) cout<<i;
        cout<<'\n';
    }


    return 0;
}