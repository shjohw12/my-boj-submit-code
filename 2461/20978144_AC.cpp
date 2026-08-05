#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;
const int inf = 1e9;

int A[N][N];
int idx[N];
priority_queue <pii, vector<pii>, greater<pii> > pq;
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    int curmax = 0;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) scanf("%d", &A[i][j]);
        sort(A[i], A[i]+m);
        curmax = max(curmax, A[i][0]);
        pq.push({A[i][0], i});
    }
    int res = inf;
    while (pq.size()) {
        pii cur = pq.top();
        pq.pop();
        res = min(res, curmax - cur.fi);
        int minclass = cur.se;
        if (idx[minclass] == m-1) break;
        pq.push({A[minclass][++idx[minclass]], minclass});
        curmax = max(curmax, A[minclass][idx[minclass]]);
    }
    printf("%d\n", res);
    return 0;
}