#include <stdio.h>
#include <memory.h>
#include <list>
#include <queue>

using namespace std;

typedef list <int> _list;
_list G[1001];
int visited[1001];

void DFS(int node)
{
    visited[node] = 1;
    printf("%d ", node);

    list <int>::iterator iter;

    for (iter = G[node].begin(); iter != G[node].end(); iter++) {
        int cur = *iter;

        if (visited[cur]) continue;
        DFS(cur);
    }
}

void BFS(int node)
{
    queue <int> q;
    q.push(node);
    visited[node] = 1;

    while (!q.empty()) {
        int tmp = q.front();
        q.pop();
        printf("%d ", tmp);

        list <int>::iterator iter;

        for (iter = G[tmp].begin(); iter != G[tmp].end(); iter++) {
            int cur = *iter;

            if (visited[cur]) continue;
            q.push(cur);
            visited[cur] = 1;
        }
    }
}

int main()
{
    int N, M, start;
    scanf("%d %d %d", &N, &M, &start);

    while (M--) {
        int t1, t2;
        scanf("%d %d", &t1, &t2);

        G[t1].push_back(t2);
        G[t2].push_back(t1);
    }

    for (int i = 1; i <= N; i++) {
        G[i].sort();
    }

    DFS(start);
    printf("\n");
    memset(visited, 0, sizeof(visited));
    BFS(start);

    return 0;
}