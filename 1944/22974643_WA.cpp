#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

unsigned char A[55][55];
bool edge[300][300];
int Set[300];

int Find(int x) {
    return Set[x] == x ? x : Set[x] = Find(Set[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        cin>>(A[i]+1);
    }
    int cnt = 0;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == 'S' || A[i][j] == 'K') {
                A[i][j] = '1' + (++cnt);
            }
        }
    }
    for (int i=1; i<=cnt; i++) Set[i] = i;
    priority_queue<pp, vector<pp>, greater<pp> > pq;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] > '1') {
                queue<pp> q;
                bool visited[55][55];
                memset(visited, false, sizeof(visited));
                visited[i][j] = true;
                q.push({0, {i, j}});
                int st = A[i][j] - '1';
                while (zmrl(q)) {
                    pp cur = q.front(); q.pop();
                    for (int k=0; k<4; k++) {
                        int ni = "0211"[k]-'1' + cur.se.fi, nj = "1102"[k]-'1' + cur.se.se;
                        if (!visited[ni][nj] && A[ni][nj] && A[ni][nj] != '1') {
                            if (A[ni][nj] > '1') {
                                int dst = A[ni][nj] - '1';
                                if (!edge[min(st,dst)][max(st,dst)]) {
                                    edge[min(st,dst)][max(st,dst)] = true;
                                    pq.push({cur.fi+1, {st, dst}});
                                }
                            }
                            visited[ni][nj] = true;
                            q.push({cur.fi+1, {ni, nj}});
                        }
                    }
                }
            }
        }
    }
    int res = 0;
    while (zmrl(pq) && cnt > 1) {
        pp cur = pq.top(); pq.pop();
        int a = Find(cur.se.fi), b = Find(cur.se.se);
        if (a == b) continue;
        res += cur.fi;
        Set[a] = b;
        cnt--;
    }
    cout << (cnt > 1 ? -1 : res) << '\n';
    return 0;
}