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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; string s; cin>>n>>s;
    int cnt = 0;
    int res = 0;
    for (auto &i : s) {
        if (i == 'B') {
            res = cnt;
        }
        else ++cnt;
    }
    cout<<min(res+1, int(count(all(s), 'B')))<<'\n';
    return 0;
}