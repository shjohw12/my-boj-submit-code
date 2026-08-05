#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int dx[] = { -1,0,0,1 }, dy[] = { 0,-1,1,0 };

char A[3030][3030];
int C[3030][3030];
int P[3030][3030];

int getsum(int r1, int c1, int r2, int c2) {
    return P[r2][c2] - P[r2][c1 - 1] - P[r1 - 1][c2] + P[r1 - 1][c1 - 1];
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int n, m; cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cnt = 0;
            for (int k = 0; k < 4; k++) {
                int ii = i + dx[k], jj = j + dy[k];
                if (A[ii][jj] != A[i][j]) {
                    ++cnt;
                }
            }
            if (cnt == 4) {
                C[i][j] = 1;
            }
            P[i][j] = P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1];
        }
    }

    int res = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            int x = min(i, j);
            int here = 1;

            for (int le = 2, ri = x; le <= ri;) {
                int mid = (le + ri) / 2;

                if (getsum(i - mid + 2, j - mid + 2, i - 1, j - 1) == (mid - 2) * (mid - 2)) {
                    if (A[i - mid + 1][j - mid + 1] != A[i - mid + 2][j - mid + 1] && A[i - mid + 1][j] != A[i - mid + 2][j] && A[i][j - mid + 1] != A[i - 1][j - mid + 1] && A[i][j] != A[i - 1][j]) {
                        here = mid;
                        le = mid + 1;
                    }
                    else {
                        ri = mid - 1;
                    }
                }
                else {
                    ri = mid - 1;
                }
            }

            res += here;
        }
    }

    cout << res << '\n';




    return 0;
}