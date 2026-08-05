#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e3+5;

int in[nsize];
vector <int> g[nsize];
queue <int> q;
vector <int> res;
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a;
        scanf("%d", &a);
        int p;
        scanf("%d", &p);
        while (--a) {
            int c;
            scanf("%d", &c);
            g[p].pb(c);
            in[c]++;
            p = c;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (in[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int p = q.front();
        q.pop();
        res.pb(p);
        for (int c : g[p]) {
            if ((--in[c]) == 0) q.push(c);
        }
    }
    if (res.size() < n) printf("0");
    else {
        for (int v : res) printf("%d\n", v);
    }
    return 0;
}