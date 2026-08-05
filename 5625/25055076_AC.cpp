#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 1e6;

int xcnt[N+5], ycnt[N+5];
int xsum[N+5], ysum[N+5];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int X[3],Y[3];

    for (int i=1; i<=n; i++) {
        for (int j=0; j<3; j++) {
            cin>>X[j]>>Y[j];
        }
        sort(X, X+3); sort(Y, Y+3);
        xcnt[X[0]+1]++;
        xcnt[X[2]]--;
        ycnt[Y[0]+1]++;
        ycnt[Y[2]]--;
    }
    xsum[0] = xcnt[0], ysum[0] = ycnt[0];
    for (int i=1; i<=N; i++) {
        xsum[i] = xsum[i-1] + xcnt[i];
        ysum[i] = ysum[i-1] + ycnt[i];
    }
    int m; cin>>m;
    while (m--) {
        char t,_; int a; cin>>t>>_>>a;
        if (t=='x') {
            cout<<xsum[a]<<'\n';
        }
        else {
            cout<<ysum[a]<<'\n';
        }
    }
    return 0;
}