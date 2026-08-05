#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> adj[20020];
bool visited[20020];
int match[20020];

bool dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) continue;
        if (!match[nxt]) {
            match[nxt] = cur;
            match[cur] = nxt;
            visited[cur] = false;
            return true;
        }
        visited[nxt] = true;
        if (dfs(match[nxt])) {
            match[nxt] = cur;
            match[cur] = nxt;
            visited[cur] = visited[nxt] = false;
            return true;
        }
        visited[nxt] = false;
    }
    visited[cur] = false;
    return false;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    int A[20020];
    for (int tc=1; tc<=TC; tc++) {
        int n,w; cin>>n>>w;
        for (int i=1; i<=2*n; i++) {
            cin>>A[i];
            adj[i].clear();
        }
        for (int i=1; i<=n; i++) {
            int j = i-1==0 ? n : i-1;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
            j = i+1==n+1 ? 1 : i+1;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
            j = i+n;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
        }
        for (int i=n+1; i<=2*n; i++) {
            int j = i-1==n ? 2*n : i-1;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
            j = i+1==2*n+1 ? n+1 : i+1;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
            j = i-n;
            if (A[i]+A[j]<=w) {
                adj[i].pb(j);
            }
        }
        int res = 2*n;
        memset(match, 0, sizeof(int)*(2*n+5));
        for (int i=1; i<=2*n; i++) {
            if (!match[i] && dfs(i)) --res;
        }
        cout<<res<<'\n';
    }
    return 0;
}