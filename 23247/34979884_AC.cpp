#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int A[305][305];


int get(int x1, int y1, int x2, int y2) {
    return A[x2][y2] - A[x1 - 1][y2] - A[x2][y1 - 1] + A[x1 - 1][y1 - 1];
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> A[i][j];
            A[i][j] += A[i - 1][j] + A[i][j - 1] - A[i - 1][j - 1];
        }
    }

    int p = 10;

    int res = 0;

    // 우하단점 (i,j)
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            for (int c = j, r = 1, cur = get(1, j, i, j);;) {

                while (r < i && cur - get(r, c, r, j) >= p) {
                    cur -= get(r, c, r, j);
                    ++r;
                }

                if (cur == p) {
                    ++res;
                }

                if (c == 1) {
                    break;
                }

                --c;
                cur += get(r, c, i, c);
            }



        }
    }



    cout << res << '\n';



    return 0;
}