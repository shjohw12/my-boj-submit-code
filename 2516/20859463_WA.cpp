#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

vector <int> adj[N];
int level[N];
queue <int> q;
vector <int> v1, v2, tmp;

int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int k;
        scanf("%d", &k);
        while (k--) {
            int a;
            scanf("%d", &a);
            adj[i].pb(a);
        }
    }
    for (int i=1; i<=n; i++) {
        if (level[i]) continue;
        tmp.clear();
        level[i] = 1;
        tmp.pb(i);
        q.push(i);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            int cnt = 0;
            for (int next : adj[cur]) {
                if (level[next]) continue;
                level[next] = level[cur] + 1;
                tmp.pb(next);
                q.push(next);
            }
        }
        set <int> s;
        for (int a : tmp) {
            if (s.count(a) > 0) {
                (level[a] & 1) ? v1.pb(a) : v2.pb(a);
                continue;
            }
            int cnt = 0, le = 0, ri = 0;
            for (int next : adj[a]) {
                if (level[a] == level[next]) {
                    cnt++;
                    if (!le) le = next;
                    else ri = next;
                }
            }
            if (level[a] & 1) {
                if (cnt >= 2) {
                    s.insert(a);
                    s.insert(le);
                    s.insert(ri);
                    v2.pb(a);
                    continue;
                }
                v1.pb(a);
            }
            else {
                if (cnt >= 2) {
                    s.insert(a);
                    s.insert(le);
                    s.insert(ri);
                    v1.pb(a);
                    continue;
                }
                v2.pb(a);
            }
        }
    }
    printf("%d ", v1.size());
    for (int a : v1) printf("%d ", a);
    printf("\n%d ", v2.size());
    for (int a : v2) printf("%d ", a);
    return 0;
}