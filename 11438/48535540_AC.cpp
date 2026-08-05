#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

const int inf = 1e18;

vector<int> adj[100100];
int par[100100], sub[100100];
int in[100100], inv[100100];
int mxchd[100100];
int top[100100];
int dep[100100];

void getsub(int cur) {
    sub[cur] = 1;

    for (auto nxt : adj[cur]) {
        if (par[cur] != nxt) {
            par[nxt] = cur;
            getsub(nxt);
            sub[cur] += sub[nxt];

            if (sub[nxt] > sub[mxchd[cur]]) {
                mxchd[cur] = nxt;
            }
        }
    }
}

int num = 0;

void hld(int cur) {
    ++num;
    in[cur] = num;
    inv[num] = cur;

    for (auto nxt : adj[cur]) {
        if (par[cur] != nxt) {
            if (nxt == mxchd[cur]) {
                top[nxt] = top[cur];
                dep[nxt] = dep[cur];
            }
            else {
                top[nxt] = nxt;
                dep[nxt] = dep[cur] + 1;
            }

            hld(nxt);
        }
    }
}


int getlca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        a = par[top[a]];
    }

    return in[a] < in[b] ? a : b;
}





signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif



    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    getsub(1);
    top[1] = 1;
    hld(1);


    int Q; cin >> Q;
    while (Q--) {
        int a, b; cin >> a >> b;
        cout << getlca(a, b) << '\n';
    }







    return 0;
}

