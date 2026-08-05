#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 100100;

struct Edge {
    int w, nxt, ridx;
    bool used;
};

vector<Edge> adj[N];
int P[N];
int A[N];
int x = inf;

void addedge(int a, int b, int c) {
    adj[a].push_back({ c,b,sz(adj[b]),false });
    adj[b].push_back({ c,a,sz(adj[a]) - 1,false });
}


void dfs(int cur, int plus = 1, int a = 0) {
    // cout << cur << ' ' << plus << ' ' << a << endl;

    P[cur] = plus;
    A[cur] = a;
    for (auto [w, nxt, ridx, used] : adj[cur]) {
        if (used) continue;
        used = 1;
        adj[nxt][ridx].used = 1;
        if (~P[nxt]) {
            if (P[cur] ^ P[nxt]) {
                if (x == inf) x = a + A[nxt];
                else {
                    if (x != a + A[nxt]) {
                        cout << "No" << '\n';
                        exit(0);
                    }
                }
            }
            else {
                if (abs(w - a - A[nxt]) & 1) {
                    cout << "No" << '\n';
                    exit(0);
                }
                if (P[cur]) {
                    if (x == inf) x = (w - a - A[nxt]) / 2;
                    else if (x != (w - a - A[nxt]) / 2) {
                        cout << "No" << '\n';
                        exit(0);
                    }
                }
                else {
                    if (x == inf) x = (a + A[nxt] - w) / 2;
                    else if (x != (a + A[nxt] - w) / 2) {
                        cout << "No" << '\n';
                        exit(0);
                    }
                }
            }
        }
        else {
            dfs(nxt, plus ^ 1, w - a);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, M; cin >> n >> M;

    while (M--) {
        int a, b, c; cin >> a >> b >> c;
        addedge(a, b, c);
    }

    memset(P, -1, sizeof(P));

    dfs(1);

    cout << "Yes" << '\n';

    vector<int> v;

    for (int i = 1; i <= n; i++) {
        v.push_back(A[i] * (P[i] ? -1 : 1));
    }

    sort(all(v));

    if (x == inf) x = v[n / 2];

    for (int i = 1; i <= n; i++) {
        cout << x * (P[i] ? 1 : -1) + A[i] << ' ';
    }
    cout << '\n';

    return 0;
}