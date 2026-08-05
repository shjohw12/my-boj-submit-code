#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int MAXN = 100100;

struct PST {
    // K = the number of trees
    // size = the number of nodes
    int st, en, K, size;
    int A[20 * MAXN];
    int lchd[20 * MAXN];
    int rchd[20 * MAXN];
    int root[MAXN + 5];

    void init(int st, int en) {
        this->st = st, this->en = en;
        K = 0, size = 1;
        init(0, st, en);
    }

    void init(int nidx, int st, int en) {
        A[nidx] = 0;
        if (st == en) {
            return;
        }
        int mid = (st + en) >> 1;

        init(lchd[nidx] = size++, st, mid);
        init(rchd[nidx] = size++, mid + 1, en);
    }

    // p번째 트리 복사하여 새로운 트리 생성
    void add(int idx, int val, int p) {
        ++K;
        A[root[K] = size] = A[root[p]];
        lchd[size] = lchd[root[p]];
        rchd[size] = rchd[root[p]];
        update(size++, st, en, idx, val);
    }

    void update(int nidx, int st, int en, int idx, int val) {
        if (st == en) {
            A[nidx] += val;

            // A[nidx].val = val;

            return;
        }

        int mid = (st + en) >> 1;

        if (idx <= mid) {
            int lidx = lchd[nidx];
            lchd[nidx] = size;

            A[size] = A[lidx];
            lchd[size] = lchd[lidx];
            rchd[size] = rchd[lidx];

            update(size++, st, mid, idx, val);
        }
        else {
            int ridx = rchd[nidx];
            rchd[nidx] = size;

            A[size] = A[ridx];
            lchd[size] = lchd[ridx];
            rchd[size] = rchd[ridx];

            update(size++, mid + 1, en, idx, val);
        }

        A[nidx] = A[lchd[nidx]] + A[rchd[nidx]];
    }

    // k-th tree query
    int solve(int k, int le, int ri) {
        return solve(root[k], st, en, le, ri);
    }

    int solve(int nidx, int st, int en, int le, int ri) {
        if (st > ri || en < le || le > ri) {
            return 0;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        return solve(lchd[nidx], st, mid, le, ri) + solve(rchd[nidx], mid + 1, en, le, ri);
    }

    // remove k trees most recently added
    void remove(int k) {
        size = root[K - k + 1];
        K -= k;
    }
} pst;


int A[100100];
vector<int> adj[100100];
int par[20][100100];
int lv[100100];
int th[100100];

void dfs(int cur) {
    pst.add(A[cur], 1, th[par[0][cur]]);
    th[cur] = pst.K;

    for (auto nxt : adj[cur]) {
        if (nxt == par[0][cur]) {
            continue;
        }
        par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }
}


int getlca(int x, int y) {
    if (lv[y] > lv[x]) {
        swap(x, y);
    }

    int d = lv[x] - lv[y];

    for (int i = 19; i >= 0; i--) {
        if (d & (1 << i)) {
            x = par[i][x];
        }
    }

    if (x == y) {
        return x;
    }


    for (int i = 19; i >= 0; i--) {
        if (par[i][x] != par[i][y]) {
            x = par[i][x], y = par[i][y];
        }
    }


    return par[0][x];
}





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> zip(n);
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        zip[i - 1] = A[i];
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    for (int i = 1; i <= n; i++) {
        A[i] = lower_bound(all(zip), A[i]) - zip.begin();
    }

    pst.init(0, sz(zip) - 1);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            par[i][j] = par[i - 1][par[i - 1][j]];
        }
    }

    int Q; cin >> Q;

    while (Q--) {
        int a, b, k; cin >> a >> b >> k;

        int lca = getlca(a, b);

        int here = -1;

        for (int le = 0, ri = sz(zip) - 1; le <= ri;) {
            int mid = (le + ri) / 2;
            if (pst.solve(th[a], 0, mid) + pst.solve(th[b], 0, mid) - pst.solve(th[lca], 0, mid) - pst.solve(th[par[0][lca]], 0, mid) >= k) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        assert(~here);

        cout << zip[here] << '\n';
    }




    return 0;
}