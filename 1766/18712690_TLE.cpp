#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
typedef pair <int, int> pii;

priority_queue < pii, vector <pii>, greater <pii> > pq;
vector <int> v[32001];
bool solved[32001];
int solve = 0;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        v[b].pb(a);
    }
    for (int i = 1; i <= n; i++) pq.push(mp(i, i));
    while (!pq.empty()) {
        pii p = pq.top();
        int d = p.second;
        pq.pop();
        vector <int>::iterator iter;
        int max = 0;
        vector <int> tmp = v[d];
        for (iter = tmp.begin(); iter != tmp.end(); iter++) {
            int chd = *iter;
            if ((!solved[chd]) && (max < chd)) max = chd;
        }
        if (max == 0) {
            printf("%d ", d);
            solved[d] = true;
            if (++solve == n) break;
        }
        else pq.push(mp(max + 1, d));
    }
    return 0;
}
