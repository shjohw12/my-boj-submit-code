#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef tuple <int, int, int, int> tp;
const int N = 205;

bool A[N][N];
bool dp[N][N][35];
queue <tp> q;

int main() {
    int k, n, m;
    scanf("%d%d%d", &k,&n,&m);
    swap(n, m);
    for (int i=2; i<=n+1; i++) {
        for (int j=2; j<=n+1; j++) {
            int a;
            scanf("%d", &a);
            if (!a) A[i][j] = true;
        }
    }
    q.push({2, 2, 0, 1});
    for (int i=0; i<=k; i++) dp[2][2][i] = true;
    while (!q.empty()) {
        tp t = q.front();
        q.pop();
        int i, j, horse, move;
        tie(i, j, horse, move) = t;
        if (i==n+1 && j==m+1) {
            printf("%d\n", move-1);
            return 0;
        }
        dp[i][j][horse] = true;
        if (A[i-1][j] && !dp[i-1][j][horse]) {
            dp[i-1][j][horse] = true;
            q.push({i-1,j,horse,move+1});
        }
        if (A[i+1][j] && !dp[i+1][j][horse]) {
            dp[i+1][j][horse] = true;
            q.push({i+1,j,horse,move+1});
        }
        if (A[i][j-1] && !dp[i][j-1][horse]) {
            dp[i][j-1][horse] = true;
            q.push({i,j-1,horse,move+1});
        }
        if (A[i][j+1] && !dp[i][j+1][horse]) {
            dp[i][j+1][horse] = true;
            q.push({i,j+1,horse,move+1});
        }
        if (horse == k) continue;

        string s1 = "0134";
        for (int l=0; l<4; l++) {
            int ll = s1[l]-'2';
            if (l&1) {
                if (A[i+ll][j+ll-1] && !dp[i+ll][j+ll-1][horse+1]) {
                    dp[i+ll][j+ll-1][horse+1] = true;
                    q.push({i+ll, j+ll-1, horse+1, move+1});
                }
                if (A[i+ll][j-ll+1] && !dp[i+ll][j-ll+1][horse+1]) {
                    dp[i+ll][j-ll+1][horse+1] = true;
                    q.push({i+ll, j-ll+1, horse+1, move+1});
                }
            }
            else {
                if (A[i+ll][j+ll+1] && !dp[i+ll][j+ll+1][horse+1]) {
                    dp[i+ll][j+ll+1][horse+1] = true;
                    q.push({i+ll, j+ll+1, horse+1, move+1});
                }
                if (A[i+ll][j-ll-1] && !dp[i+ll][j-ll-1][horse+1]) {
                    dp[i+ll][j-ll-1][horse+1] = true;
                    q.push({i+ll, j-ll-1, horse+1, move+1});
                }
            }
        }
    }
    printf("-1\n");
    return 0;
}