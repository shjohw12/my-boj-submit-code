using namespace std;

#include <stdio.h>
#include <memory.h>
#include <vector>

vector <pair <int, int>> T[10001];
bool visited[10001];

int traverse(int node, int cur)
{
    visited[node] = true;
    vector <pair <int, int>> v = T[node];
    vector <pair <int, int>>::iterator iter;
    int res = cur;
    for (iter = v.begin(); iter != v.end(); iter++) {
        pair <int, int> p = *iter;
        if (visited[p.first]) continue;
        int w = traverse(p.first, cur + p.second);
        if (w > res) res = w;
    }

    return res;
}

int main()
{
    int n;
    scanf("%d", &n);

    while (getchar() != EOF) {
        int t1, t2, w;
        scanf("%d %d %d", &t1, &t2, &w);
        T[t1].push_back(make_pair(t2, w));
        T[t2].push_back(make_pair(t1, w));
    }

    int max = 0;
    for (int i = 1; i <= n; i++) {
        int tmp = traverse(i, 0);
        if (tmp > max) max = tmp;
        memset(visited, false, sizeof(visited));
    }

    printf("%d", max);

    return 0;
}