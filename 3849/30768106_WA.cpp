#include<bits/stdc++.h>
using namespace std;
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int n,T; cin>>n>>T;
        if (n == 0) break;

        string s; cin>>s;
        vector<int> A(n);
        for (int i=0; i<n; i++) {
            if (s[i] == 'A') A[i] = 0;
            else if (s[i] == 'G') A[i] = 1;
            else if (s[i] == 'T') A[i] = 2;
            else A[i] = 3;
        }

        vector<vector<int>> adj(n<<2), rev(n<<2);

        auto addedge = [&](int st, int en) {
            adj[st].push_back(en);
            rev[en].push_back(st);
        };


        while (T--) {
            int k; char t; cin>>k>>t;
            vector<int> v(k);
            for (auto &i : v) cin>>i;
            for (int i=0,j=sz(v)-1; i<j; i++,j--) {
                int l = v[i], r = v[j];
                int x = A[r] - A[l];
                x = (x+4)%4;

                if (x == 0) {
                    addedge(l<<2, r<<2);
                    addedge(r<<2, l<<2);

                    addedge(l<<2|2, r<<2|2);
                    addedge(r<<2|2, l<<2|2);

                    addedge(l<<2|3, r<<2|3);
                    addedge(r<<2|3, l<<2|3);
                }
                else if (x == 1) {
                    addedge(l<<2, r<<2|3);
                    addedge(r<<2|3, l<<2);

                    addedge(l<<2|2, r<<2);
                    addedge(r<<2, l<<2|2);

                    addedge((l<<2)^1, l<<2|2);
                    addedge((l<<2|2)^1, l<<2);

                    addedge((r<<2)^1, r<<2|3);
                    addedge((r<<2|3)^1, r<<2);
                }
                else if (x == 2) {
                    addedge(l<<2, l<<2|1);
                    addedge(r<<2, r<<2|1);

                    addedge(l<<2|2, r<<2|3);
                    addedge(r<<2|2, l<<2|3);
                    addedge(l<<2|3, r<<2|2);
                    addedge(r<<2|3, l<<2|2);
                }
                else if (x == 3) {
                    swap(l,r);
                    addedge(l<<2, r<<2|3);
                    addedge(r<<2|3, l<<2);

                    addedge(l<<2|2, r<<2);
                    addedge(r<<2, l<<2|2);

                    addedge((l<<2)^1, l<<2|2);
                    addedge((l<<2|2)^1, l<<2);

                    addedge((r<<2)^1, r<<2|3);
                    addedge((r<<2|3)^1, r<<2);
                }
                else {
                    assert(0);
                }
            }
        }

        for (int i=0; i<n; i++) {
            addedge(i<<2|2, i<<2|1);
            // addedge(i<<2|3, i<<2|1);
        }

        for (int i=0; i<n-1; i++) {
            int j = i+1;

            addedge(i<<2|1, j<<2);
            addedge(j<<2|1, i<<2);
        }

        vector<int> post;
        vector<bool> vis(n<<2);

        function<void(int)> getpost = [&](int cur) {
            vis[cur] = 1;
            for (auto nxt : rev[cur]) {
                if (!vis[nxt]) {
                    getpost(nxt);
                }
            }
            post.push_back(cur);
        };

        vector<int> sccinv(n<<2);
        int scc_num = 0;

        function<void(int)> getscc = [&](int cur) {
            sccinv[cur] = scc_num;
            vis[cur] = 0;
            for (auto nxt : adj[cur]) {
                if (vis[nxt]) {
                    getscc(nxt);
                }
            }
        };

        for (int i=0; i<n<<2; i++) {
            if (!vis[i]) getpost(i);
        }

        reverse(all(post));

        for (auto i : post) {
            if (vis[i]) {
                ++scc_num;
                getscc(i);
            }
        }

        bool ok = 1;

        for (int i=0; i<n; i++) {
            if (sccinv[i<<2] == sccinv[i<<2|1] || sccinv[i<<2|2] == sccinv[i<<2|3]) {
                ok = 0;
                break;
            }
        }

        cout<<(ok ? "YES" : "NO")<<'\n';
    }


    return 0;
}