#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <pii, pii> pp;
const int N = 2e5+5;
const int inf = 1e9;

char A[55][55];
int dp[55][55][2];
queue <pp> q;
int main() {
    int n; scanf("%d", &n);
    int b=0, e=0;
    pii st, en;
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=n; j++) {
            char c = getchar();
            if (c != '1') {
                A[i][j] = c;
                if (c == 'B') {
                    st = {i,j};
                }
                else if (c == 'E') {
                    en = {i,j};
                }
            }
            dp[i][j][0] = dp[i][j][1] = inf;
        }
    }
    if (A[st.fi-1][st.se] == 'B') {
        b=1;
        st.fi--;
    }
    else st.se--;

    if (A[en.fi-1][en.se] == 'E') {
        e=1;
        en.fi--;
    }
    else en.se--;
    dp[st.fi][st.se][b] = 0;
    q.push({st, {0,b}});
    while (q.size()) {
        pp cur = q.front(); q.pop();
        if (cur.fi == en && cur.se.se == e) continue;
        int r = cur.fi.fi, c = cur.fi.se, move = cur.se.fi, type = cur.se.se;
        if (!type) {
            // up
            if (A[r-1][c-1] && A[r-1][c] && A[r-1][c+1] && dp[r-1][c][0] > move+1) {
                dp[r-1][c][0] = move+1;
                q.push({{r-1,c}, {move+1, 0}});
            }
            // down
            if (A[r+1][c-1] && A[r+1][c] && A[r+1][c+1] && dp[r+1][c][0] > move+1) {
                dp[r+1][c][0] = move+1;
                q.push({{r+1,c}, {move+1, 0}});
            }
            // left
            if (A[r][c-2] && dp[r][c-1][0] > move+1) {
                dp[r][c-1][0] = move+1;
                q.push({{r,c-1}, {move+1, 0}});
            }
            // right
            if (A[r][c+2] && dp[r][c+1][0] > move+1) {
                dp[r][c+1][0] = move+1;
                q.push({{r,c+1}, {move+1, 0}});
            }
            // rotate
            bool flag = true;
            for (int i=r-1; i<=r+1; i++) {
                for (int j=c-1; j<=c+1; j++) {
                    if (!A[i][j]) {
                        flag = false;
                        break;
                    }
                }
                if (!flag) break;
            }
            if (flag && dp[r][c][1] > move+1) {
                dp[r][c][1] = move+1;
                q.push({{r,c}, {move+1, 1}});
            }
            continue;
        }
        // up
        if (A[r-2][c] && dp[r-1][c][1] > move+1) {
            dp[r-1][c][1] = move+1;
            q.push({{r-1,c}, {move+1,1}});
        }
        // down
        if (A[r+2][c] && dp[r+1][c][1] > move+1) {
            dp[r+1][c][1] = move+1;
            q.push({{r+1,c}, {move+1,1}});
        }
        // left
        if (A[r-1][c-1] && A[r][c-1] && A[r+1][c-1] && dp[r][c-1][1] > move+1) {
            dp[r][c-1][1] = move+1;
            q.push({{r,c-1}, {move+1, 1}});
        }
        // right
        if (A[r-1][c+1] && A[r][c+1] && A[r+1][c+1] && dp[r][c+1][1] > move+1) {
            dp[r][c+1][1] = move+1;
            q.push({{r,c+1}, {move+1,1}});
        }
        // rotate
        bool flag = true;
        for (int i=r-1; i<=r+1; i++) {
            for (int j=c-1; j<=c+1; j++) {
                if (!A[i][j]) {
                    flag = false;
                    break;
                }
            }
            if (!flag) break;
        }
        if (flag && dp[r][c][0] > move+1) {
            dp[r][c][0] = move+1;
            q.push({{r,c}, {move+1,0}});
        }
    }
    printf("%d\n", (dp[en.fi][en.se][e] == inf) ? 0 : dp[en.fi][en.se][e]);
    return 0;
}