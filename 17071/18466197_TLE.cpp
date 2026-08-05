#include <stdio.h>
#include <queue>
using namespace std;
#define MAX 500000
#define mp make_pair
#define pii pair <int, int>

bool A[MAX+1][1001];
queue <pii> q;
int main()
{
    int n, k;
    scanf("%d %d", &n, &k);
    q.push(mp(n, 0));
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        int didx = k + ((p.second)*(p.second + 1)) / 2;
        if ((p.first < 0) || (p.first > MAX) || (didx > MAX)) continue;
        if (A[p.first][p.second]) continue;
        A[p.first][p.second] = true;
        if (p.first == didx) {
            printf("%d", p.second);
            return 0;
        }
        q.push(mp(p.first + 1, p.second + 1));
        q.push(mp(p.first - 1, p.second + 1));
        q.push(mp(p.first * 2, p.second + 1));
    }
    printf("-1");
    return 0;
}