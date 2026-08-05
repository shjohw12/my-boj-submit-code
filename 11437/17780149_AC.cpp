#include <stdio.h>
#include <vector>
using namespace std;

vector <int> T[50001];
pair <int, int> M[50001];

void DFS(int idx, int par, int lev)
{
    vector <int> cur = T[idx];
    vector <int>::iterator iter;
    for (iter = cur.begin(); iter != cur.end(); iter++) {
        int node = *iter;
        if (node == par) continue;
        M[node] = make_pair(idx, lev);
        DFS(node, idx, lev+1);
    }
}

int main()
{
    int n;
    scanf("%d", &n);
    n--;
    while (n--) {
        int t1, t2;
        scanf(" %d %d", &t1, &t2);
        T[t1].push_back(t2);
        T[t2].push_back(t1);
    }
    M[1].second = 0;
    DFS(1, 0, 1);
    int m;
    scanf(" %d", &m);
    while (m--) {
        int t1, t2;
        scanf(" %d %d", &t1, &t2);
        int l1 = M[t1].second, l2 = M[t2].second;
        if (l1 < l2) {
            int tmp = t1;
            t1 = t2;
            t2 = tmp;
            tmp = l1;
            l1 = l2;
            l2 = tmp;
        }
        for (int i = l1; i > l2; i--) t1 = M[t1].first;
        while (t1 != t2) {
            t1 = M[t1].first;
            t2 = M[t2].first;
        }
        printf("%d\n", t1);
    }
    return 0;
}