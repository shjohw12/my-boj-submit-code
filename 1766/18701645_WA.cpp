#include <bits/stdc++.h>
using namespace std;
#define pb push_back

vector <int> v[32001];
bool visited[32001];

void f(int idx) {
    if (visited[idx]) return;
    visited[idx] = true;
    vector <int>::iterator iter;
    for (iter = v[idx].begin(); iter != v[idx].end(); iter++) f(*iter);
    printf("%d ", idx);
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        v[b].pb(a);
    }
    for (int i = 1; i <= n; i++) sort(v[i].begin(), v[i].end());
    for (int i = 1; i <= n; i++) f(i);
    return 0;
}