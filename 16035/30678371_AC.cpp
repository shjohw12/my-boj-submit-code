#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int n;
int A[10][10];
int S[10];

int dfs(int x, int y) {
    if (y == 1) {
        if (S[x-1]) return 0;
        if (x == n+1) return 1;
    }

    if (A[x][y] || x == y) return y == n ? dfs(x+1, 1) : dfs(x, y+1);

    int ret = 0;

    A[x][y] = 1;
    S[x]++;
    A[y][x] = -1;
    S[y]--;

    ret += y == n ? dfs(x+1, 1) : dfs(x, y+1);

    A[x][y] = -1;
    S[x] -= 2;
    A[y][x] = 1;
    S[y] += 2;

    ret += y == n ? dfs(x+1, 1) : dfs(x, y+1);

    A[x][y] = A[y][x] = 0;
    S[x]++;
    S[y]--;

    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        cin>>n;
        if (n == 0) break;
        memset(A, 0, sizeof(A));
        memset(S, 0, sizeof(S));
        int m; cin>>m;
        while (m--) {
            int x,y; cin>>x>>y;
            A[x][y] = 1;
            S[x]++;
            A[y][x] = -1;
            S[y]--;
        }
        cout<<dfs(1,1)<<'\n';
    }


    return 0;
}