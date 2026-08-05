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

int n;
int adj[1010][1010];

void dfs(int cur) {

    for (int nxt=1; nxt<=n; nxt++) {
        if (adj[cur][nxt]) {
            adj[cur][nxt]--;
            adj[nxt][cur]--;
            dfs(nxt);
        }
    }

    cout<<cur<<' ';
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>adj[i][j];
    }

    for (int i=1; i<=n; i++) {
        int cnt = 0;
        for (int j=1; j<=n; j++) {
            cnt += adj[i][j];
        }
        if (cnt & 1) {
            cout<<-1<<'\n';
            return 0;
        }
    }


    dfs(1);
    cout<<'\n';


    return 0;
}