#include <bits/stdc++.h>
using namespace std;
#define pb push_back

vector <int> v[32001];
int in[32001];
queue <int> q;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        v[a].pb(b);
        in[b]++;
    }
    for (int i = 1; i <= n; i++) {
        if (in[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int t = q.front();
        q.pop();
        printf("%d ", t);
        vector <int>::iterator iter;
        for (iter = v[t].begin(); iter != v[t].end(); iter++) {
            int chd = *iter;
            if ((--in[chd]) == 0) q.push(chd);
        }
    }
    return 0;
}