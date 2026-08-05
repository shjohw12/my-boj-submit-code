#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
pi A[25];
vector<pi> choice;
double res;
pi val;

void dfs(int idx, int cnt) {
    if (!cnt) {
        pi tmp = val;
        for (auto &i : choice) {
            tmp.x -= 2*i.x;
            tmp.y -= 2*i.y;
        }
        res = min(res, sqrt((double)tmp.x*tmp.x + tmp.y*tmp.y));
        return;
    }
    for (int i=idx; i<=n; i++) {
        choice.pb(A[i]);
        dfs(i+1, cnt-1);
        choice.pop_back();
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        val = pi(0,0);
        for (int i=1; i<=n; i++) {
            cin>>A[i].x>>A[i].y;
            val.x += A[i].x;
            val.y += A[i].y;
        }
        res = 1e18;
        dfs(1, n/2);
        cout<<res<<'\n';
    }
    return 0;
}