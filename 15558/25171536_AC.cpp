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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    char A[100100], B[100100]; cin>>(A+1)>>(B+1);
    A[0] = B[0] = '0';
    vector<int> adj[200200];
    int T = 2*n+1;
    for (int i=1; i<=n; i++) {
        if (A[i]) {
            if (A[i-1] == '1') {
                adj[i].pb(i-1);
            }

            if (i==n) {
                adj[i].pb(T);
            }
            else {
                if (A[i+1] == '1') {
                    adj[i].pb(i+1);
                }
            }

            if (i+k>n) {
                adj[i].pb(T);
            }
            else {
                if (B[i+k] == '1') {
                    adj[i].pb(i+k+n);
                }
            }
        }
        if (B[i]) {
            if (B[i-1] == '1') {
                adj[i+n].pb(i-1+n);
            }

            if (i==n) {
                adj[i+n].pb(T);
            }
            else {
                if (B[i+1] == '1') {
                    adj[i+n].pb(i+1+n);
                }
            }

            if (i+k>n) {
                adj[i+n].pb(T);
            }
            else {
                if (A[i+k] == '1') {
                    adj[i+n].pb(i+k);
                }
            }
        }
    }
    queue<int> q;
    int lv[200200];
    memset(lv, -1, sizeof(lv));
    lv[1] = 0;
    q.push(1);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (lv[nxt] != -1) continue;
            if (nxt<=n && lv[cur]+1<nxt) {
                lv[nxt] = lv[cur]+1;
                q.push(nxt);
            }
            else if (nxt>n && lv[cur]+1<nxt-n) {
                lv[nxt] = lv[cur]+1;
                q.push(nxt);
            }
        }
    }
    cout<<(lv[T]==-1 ? 0 : 1)<<'\n';
    return 0;
}