#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int dp[505][505];
// 1 자신이 이김 2 상대가 이김
int main() {
    int A[3]; scanf("%d%d%d", A, A+1, A+2);
    for (int i=0; i<A[0]; i++) {
        for (int j=0; j<A[0]; j++) dp[i][j] = 2;
    }
    for (int i=0; i<=500; i++) {
        for (int j=0; j<=500; j++) {
            if (dp[i][j]) continue;
            bool flag = false;
            for (int k=0; k<3; k++) {
                if (i-A[k] < 0) continue;
                if (dp[i-A[k]][j] == 2) {
                    flag = true;
                    break;
                }
            }
            if (flag) {
                dp[i][j] = 1;
                continue;
            }
            for (int k=0; k<3; k++) {
                if (j-A[k] < 0) continue;
                if (dp[i][j-A[k]] == 2) {
                    flag = true;
                    break;
                }
            }
            dp[i][j] = (flag) ? 1 : 2;
        }
    }
    int cnt = 5;
    while (cnt--) {
        int k1,k2; scanf("%d%d", &k1,&k2);
        printf("%c\n", (dp[k1][k2] == 1) ? 'A' : 'B');
    }
    return 0;
}