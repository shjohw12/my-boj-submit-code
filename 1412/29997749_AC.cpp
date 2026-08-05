#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[105][105];
vector<int> adj[105];
bool vis[105];
bool fin[105];

void dfs(int cur) {
    vis[cur] = 1;

    for (auto nxt : adj[cur]) {
        if (!fin[nxt] && vis[nxt]) {
            cout<<"NO"<<'\n';
            exit(0);
        }
        if (!vis[nxt]) {
            dfs(nxt);
        }
    }

    fin[cur] = 1;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);


    for (int i=1; i<=n; i++) {
        for (int j=i; j<=n; j++) {
            if (i == j) {
                if (A[i][j] == 'Y') {
                    cout<<"NO"<<'\n';
                    return 0;
                }
                continue;
            }


            if (A[i][j] != A[j][i]) {
                if (A[i][j] == 'Y') {
                    adj[i].push_back(j);
                }
                else {
                    adj[j].push_back(i);
                }
            }
        }
    }

    for (int i=1; i<=n; i++) {
        if (!vis[i]) dfs(i);
    }

    cout<<"YES"<<'\n';

    return 0;
}