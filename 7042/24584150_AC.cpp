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
const int dx[] = {-1,0,0,1};
const int dy[] = {0,-1,1,0};

int A[505][505];
int Idx[505][505];
int idx;

void dfs(int ro, int co) {
    Idx[ro][co] = idx;
    for (int k=0; k<4; k++) {
        int r = ro+dx[k], c = co+dy[k];
        if (!Idx[r][c] && A[ro][co] == A[r][c]) dfs(r, c);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m,n; cin>>m>>n;
    memset(A, -1, sizeof(A));
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin>>A[i][j];
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (!Idx[i][j]) {
                idx++;
                dfs(i,j);
            }
        }
    }
    vector<int> ind(idx+5, 0);
    vector<int> outd(idx+5, 0);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            for (int k=0; k<4; k++) {
                int ii = i+dx[k], jj = j+dy[k];
                if (A[i][j] < A[ii][jj]) {
                    int st = Idx[ii][jj], en = Idx[i][j];
                    outd[st]++; ind[en]++;
                }
            }
        }
    }
    int source = 0, sink = 0;
    for (int i=1; i<=idx; i++) {
        if (!ind[i] && !outd[i]) {
            cout<<0<<'\n';
            return 0;
        }
        if (!ind[i]) source++;
        if (!outd[i]) sink++;
    }
    cout<<max(source, sink)<<'\n';
    return 0;
}