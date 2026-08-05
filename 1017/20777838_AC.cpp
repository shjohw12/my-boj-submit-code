#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

vector <int> v1,v2, adj[55];
int A[55], B[55];
bitset<2000> notPrime;
bitset<55> visited;

bool dfs(int vtx, int p) {
    visited[vtx] = true;
    for (int next : adj[vtx]) {
        if (next == p) continue;
        if (B[next] < 0 || (!visited[B[next]] && dfs(B[next], p))) {
            A[vtx] = next;
            B[next] = vtx;
            return true;
        }
    }
    return false;
}

int main() {
    int n, a; scanf("%d %d", &n, &a);
    v1.pb(a);
    for (int i = 1; i < n; i++) {
        scanf("%d", &a);
        if ((v1[0]^a)&1) v2.pb(a);
        else v1.pb(a);
    }
    if (v1.size() != (n /= 2)) {
        printf("-1");
        return 0;
    }
    for (int i = 4; i < 2000; i += 2) notPrime[i] = true;
    for (int i = 2; i < 2000; i++) {
        if (!notPrime[i]) {
            for (int j = i*3; j < 2000; j += i*2) notPrime[j] = true;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!notPrime[v1[i] + v2[j]]) adj[i].pb(j);
        }
    }
    vector <int> res;
    for (int a : adj[0]) {
        memset(A, -1, sizeof(int)*n), memset(B, -1, sizeof(int)*n);
        A[0] = a, B[a] = 0;
        int cnt = 0;
        for (int i = 1; i < n; i++) {
            if (A[i] < 0) {
                visited.reset();
                if (dfs(i, a)) cnt++;
            }
        }
        if (cnt == n-1) res.pb(v2[a]);
    }
    if (res.size() < 1) printf("-1");
    else {
        sort(res.begin(), res.end());
        for (int a : res) printf("%d ", a);
    }
    return 0;
}