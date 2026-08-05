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
    int st = 0;
    for (int i=1; i<=n; i++) {
        int k;
        scanf("%d", &k);
        // assert(k==0 || k==m);
        // if (k==0 || k==m) {
            // printf("NO");
            // return 0;
        // }
        int cnt = 0;
        for (int j=0; j<m; j++) {
            scanf("%d", &A[i][j]);
            if (A[i][j] == 1) {
                st |= (1<<j);
                cnt++;
            }
        }
        able[i] = k-cnt;
    }
    int rp = m-1;
    for (int i=n; i>=1; i--) {
        if (!able[i]) continue;
        while (able[i] && rp >= 0) {
            while (rp >= 0 && (st & (1<<rp))) rp--;
            if (rp < 0) {
                printf("YES");
                return 0;
            }
            able[i]--;
            st |= (1<<(rp--));
        }
        if (rp < 0) {
            printf("YES");
            return 0;
        }
    }
    for (int i=0; i<m; i++) {
        if (!(st & (1<<i))) {
            printf("NO");
            return 0;
        }
    }
    printf("YES");
    return 0;
}