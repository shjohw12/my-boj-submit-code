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

int adj[1001001];
int A[1001001], invB[1001001];
bool visited[1001001];
int cycle;

void dfs(int cur) {
    visited[cur] = true;
    if (!visited[adj[cur]]) dfs(adj[cur]);
    else cycle++;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        invB[a] = i;
    }
    for (int i=1; i<=n; i++) {
        adj[i]=invB[A[i]];
    }
    for (int i=1; i<=n; i++) {
        if (!visited[i]) dfs(i);
    }
    cout<<n-cycle<<'\n';
    return 0;
}