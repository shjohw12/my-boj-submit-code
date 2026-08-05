#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e5+5;

int n;

vector <int> adj[nmax];
int level[nmax];

int segidx[nmax];
pii tree[nmax*4];
int idx = 0;

int query(int left, int right) {
    int ret, curlev = nmax;
    for (left += n*2-1, right += n*2-1; left <= right; left /= 2, right /= 2) {
        if (left & 1) {
            if (tree[left].fi < curlev) {
                ret = tree[left].se;
                curlev = tree[left].fi;
            }
            left++;
        }
        if (!(right & 1)) {
            if (tree[right].fi < curlev) {
                ret = tree[right].se;
                curlev = tree[right].fi;
            }
            right--;
        }
    }
    return ret;
}

void dfs(int vtx, int lev) {
    level[vtx] = lev;
    segidx[vtx] = idx;
    tree[n*2-1 + (idx++)] = {lev, vtx};
    for (int next : adj[vtx]) {
        if (level[next] == 0) {
            dfs(next, lev + 1);
            tree[n*2-1 + (idx++)] = {lev, vtx};
        }
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfs(1, 1);
    for (int i = (n-1)*2; i > 0; i--) {
        tree[i] = (tree[i*2].fi < tree[i*2+1].fi) ? tree[i*2] : tree[i*2+1];
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int a,b;
        scanf("%d%d", &a,&b);
        printf("%d\n", query(min(segidx[a], segidx[b]), max(segidx[a], segidx[b])));
    }
    return 0;
}