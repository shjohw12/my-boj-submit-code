#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;

int n;
bool visited[N][N];
pii dir[6];
int res;

void f(int x, int y, int s, int cnt) {
    if (s < 0) s += 6;
    if (s > 5) s -= 6;
    x += dir[s].fi, y += dir[s].se;
    if (visited[x][y]) {
        if (cnt == n) res++;
        return;
    }
    if (cnt == n) return;
    visited[x][y] = true;
    f(x, y, s-1, cnt+1);
    f(x, y, s+1, cnt+1);
    visited[x][y] = false;
}

int main() {
    scanf("%d", &n);
    dir[0] = {0, 2};
    dir[1] = {1, 1};
    dir[2] = {1, -1};
    dir[3] = {0, -2};
    dir[4] = {-1, -1};
    dir[5] = {-1, 1};
    visited[50][50] = true;
    f(50, 50, 0, 0);
    printf("%d\n", res);
    return 0;
}