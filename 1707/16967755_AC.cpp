#include <stdio.h>
#include <memory.h>
#include <vector>
#include <queue>

using namespace std;

vector <int> G[20001];
bool visited[20001];
int set[20001]; // 0 for unknown, 1 for set 1, 2 for set 2

int BFS(int node)
{
    queue <int> q;
    q.push(node);
    set[node] = 1;

    while (!q.empty()) {
        int tmp = q.front();
        int tmp_set = set[tmp];
        visited[tmp] = 1;
        q.pop();

        vector <int>::iterator iter;
        for (iter = G[tmp].begin(); iter != G[tmp].end(); iter++) {
            int cur = *iter;
            if (visited[cur]) continue;
            int cur_set = set[cur];
            if (!cur_set) {
                if (tmp_set == 1) set[cur] = 2;
                else set[cur] = 1;
            }
            else {
                if (tmp_set == cur_set) return 0;
            }
            q.push(cur);
        }
    }
    return 1;
}

int main()
{
    int k;
    scanf("%d", &k);

    while (k--) {
        int V, E;
        scanf("%d %d", &V, &E);

        while (E--) {
            int t1, t2;
            scanf("%d %d", &t1, &t2);
            G[t1].push_back(t2);
            G[t2].push_back(t1);
        }

        bool yes_flag = true;
        for (int i = 1; i <= V; i++) {
            if (visited[i]) continue;
            if (!BFS(i)) {
                printf("NO\n");
                yes_flag = false;
                break;
            }
        }
        if (yes_flag) printf("YES\n");

        if (k) {
            for (int i = 1; i <= V; i++) {
                G[i].clear();
            }
            memset(visited, false, sizeof(visited));
            memset(set, 0, sizeof(set));
        }
    }
    return 0;
}