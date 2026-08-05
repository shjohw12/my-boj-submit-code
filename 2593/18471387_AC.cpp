#include <stdio.h>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

vector <int> E[101];
vector <int> F[100001];
queue <int> q;
int prevFloor[100001];
int prevElev[100001];
bool visited[101];
int main()
{
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= m; i++) {
        int x, y;
        scanf(" %d %d", &x, &y);
        while (x <= n) {
            E[i].push_back(x);
            F[x].push_back(i);
            x += y;
        }
    }
    int a, b;
    scanf(" %d %d", &a, &b);
    q.push(a);
    prevFloor[a] = -1;
    while (!q.empty()) {
        int qd = q.front();
        q.pop();
        if (qd == b) {
            stack <int> s;
            s.push(prevElev[qd]);
            qd = prevFloor[qd];
            while (qd != a) {
                s.push(prevElev[qd]);
                qd = prevFloor[qd];
            }
            printf("%d\n", s.size());
            while (!s.empty()) {
                printf("%d\n", s.top());
                s.pop();
            }
            return 0;
        }
        vector <int> v1 = F[qd];
        vector <int>::iterator iter1;
        for (iter1 = v1.begin(); iter1 != v1.end(); iter1++) {
            if (visited[*iter1]) continue;
            visited[*iter1] = true;
            vector <int> v2 = E[*iter1];
            vector <int>::iterator iter2;
            for (iter2 = v2.begin(); iter2 != v2.end(); iter2++) {
                int next = *iter2;
                if (!prevFloor[next]) {
                    prevFloor[next] = qd;
                    prevElev[next] = *iter1;
                    q.push(next);
                }
            }
        }
    }
    printf("-1");
    return 0;
}