#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
using ti = tuple<int,int,int>;

vector<ti> v;
vector<ti> choice;
int res = inf;
int n,R,G,B;

void dfs(int idx, int cnt) {
    if (!cnt) {
        int rsum=0, gsum=0, bsum=0;
        for (auto &[r,g,b] : choice) {
            rsum += r;
            gsum += g;
            bsum += b;
        }
        rsum/=sz(choice); gsum/=sz(choice); bsum/=sz(choice);
        res = min(res, abs(R-rsum)+abs(G-gsum)+abs(B-bsum));
        return;
    }
    for (int i=idx; i<n; i++) {
        choice.pb(v[i]);
        dfs(i+1, cnt-1);
        choice.pop_back();
    }
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    v.resize(n);
    for (auto &[a,b,c] : v) cin>>a>>b>>c;
    cin>>R>>G>>B;
    for (int i=2; i<=7; i++) {
        dfs(0, i);
    }
    cout<<res<<'\n';
    return 0;
}