#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <list>

using namespace std;

vector < list <int> > G(2000);
int visited[2000];
int cnt = 0;

void f(int n)
{
    cnt++;
    if (cnt == 5) {
        printf("1");
        exit(0);
    }
    visited[n] = 1;

    list <int>::iterator iter;

    for (iter = G[n].begin(); iter != G[n].end(); iter++) {
        int cur = *iter;
        if (visited[cur]) continue;

        f(cur);
        visited[cur] = 0;
        cnt--;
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

    for (int i = 0; i < N; i++) {
        f(i);
        visited[i] = 0;
        cnt--;
    }

    printf("0");
    return 0;
}