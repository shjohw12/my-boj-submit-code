#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef tuple <int, int, int, int> tp;
const int N = 105;

bool A[N][N];
bool dp[N][N][5];
queue <tp> q;

int left(int x) {
    if (x==4) return 1;
    if (x==1) return 3;
    if (x==3) return 2;
    if (x==2) return 4;
}

int right(int x) {
    if (x==4) return 2;
    if (x==2) return 3;
    if (x==3) return 1;
    if (x==1) return 4;
}

int main() {
    int n,m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            int a;
            scanf("%d", &a);
            if (!a) A[i][j] = true;
        }
    }
    int a, b, c;
    scanf("%d%d%d", &a,&b,&c);
    tp st = {a, b, c, 0};
    dp[a][b][c] = true;
    scanf("%d%d%d", &a,&b,&c);
    q.push(st);
    while (q.size()) {
        tp cur = q.front();
        q.pop();
        int row, col, dir, move;
        tie(row, col, dir, move) = cur;
        if (row == a && col == b && dir == c) {
            printf("%d\n", move);
            return 0;
        }
        bool wall = false;
        int nrow = row+(dir==3?1:0 + dir==4?-1:0), ncol = col+(dir==2?-1:0 + dir==1?1:0);
        if (!A[nrow][ncol]) wall = true;
        if (!wall && !dp[nrow][ncol][dir]) {
            dp[nrow][ncol][dir] = true;
            q.push({nrow, ncol, dir, move+1});
        }
        nrow = row+(dir==3?2:0 + dir==4?-2:0), ncol = col+(dir==2?-2:0 + dir==1?2:0);
        if (!A[nrow][ncol]) wall = true;
        if (!wall && !dp[nrow][ncol][dir]) {
            dp[nrow][ncol][dir] = true;
            q.push({nrow, ncol, dir, move+1});
        }
        nrow = row+(dir==3?3:0 + dir==4?-3:0), ncol = col+(dir==2?-3:0 + dir==1?3:0);
        if (!A[nrow][ncol]) wall = true;
        if (!wall && !dp[nrow][ncol][dir]) {
            dp[nrow][ncol][dir] = true;
            q.push({nrow, ncol, dir, move+1});
        }
        if (!dp[row][col][left(dir)]) {
            dp[row][col][left(dir)] = true;
            q.push({row, col, left(dir), move+1});
        }
        if (!dp[row][col][right(dir)]) {
            dp[row][col][right(dir)] = true;
            q.push({row, col, right(dir), move+1});
        }
    }
    return 0;
}