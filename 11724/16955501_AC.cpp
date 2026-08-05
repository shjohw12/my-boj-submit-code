#include <stdio.h>
#include <list>

using namespace std;

typedef list <int> _list;
_list G[1001];
int visited[1001];

void DFS(int node)
{
    visited[node] = 1;

    list <int>::iterator iter;

    for (iter = G[node].begin(); iter != G[node].end(); iter++) {
        int cur = *iter;
        if (visited[cur]) continue;
        DFS(cur);
    }
}

int main()
{
    int N, M;
    scanf("%d %d", &N, &M);

    while (M--) {
        int t1, t2;
        scanf("%d %d", &t1, &t2);

        G[t1].push_back(t2);
        G[t2].push_back(t1);
    }

    int cnt = 0;
    for (int i = 1; i <= N; i++) {
        if (visited[i]) continue;
        DFS(i);
        cnt++;
    }

    printf("%d", cnt);

    return 0;
}