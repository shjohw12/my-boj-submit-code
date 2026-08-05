#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int A[105][15], able[105];
int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    int st = 0, en = 0;
    for (int i=1; i<=n; i++) {
        int k;
        scanf("%d", &k);
        if (k==0 || k==m) {
            printf("NO");
            return 0;
        }
        int cnt = 0;
        for (int j=0; j<m; j++) {
            en |= (1<<j);
            scanf("%d", &A[i][j]);
            if (A[i][j] == 1) {
                st |= (1<<j);
                cnt++;
            }
        }
        able[i] = k-cnt;
    }
    for (int i=n; i>=1; i--) {
        for (int j=m-1; j>=0 && able[i]; j--) {
            if (A[i][j] >= 0) break;
            if (st & (1<<j)) continue;
            able[i]--;
            st |= (1<<j);
        }
        if (st == en) {
            printf("YES");
            return 0;
        }
    }
    printf("%s\n", (st==en) ? "YES" : "NO");
    return 0;
}