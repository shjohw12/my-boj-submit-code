#include <bits/stdc++.h>
using namespace std;
#define pb push_back

vector <int> v[32001];
priority_queue < int, vector <int>, greater <int> > pq;
int in[32001];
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
        if (in[i] == 0) {
            pq.push(i);
            in[i] = -1;
        }
    }
    while (!pq.empty()) {
        int t = pq.top();
        printf("%d ", t);
        pq.pop();
        vector <int>::iterator iter;
        for (iter = v[t].begin(); iter != v[t].end(); iter++) {
            in[*iter]--;
        }
        for (int i = 1; i <= n; i++) {
            if (in[i] == 0) {
                pq.push(i);
                in[i] = -1;
            }
        }
    }
    return 0;
}