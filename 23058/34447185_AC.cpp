#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    vector<vector<int>> A(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }


    int res = inf;

    for (int bit = 0; bit < 1 << (2 * n); bit++) {

        auto B = A;


        for (int x = 0; x < 2 * n; x++) {

            if (bit & (1 << x)) {

                // x행
                if (x < n) {
                    for (int j = 0; j < n; j++) {
                        B[x][j] ^= 1;
                    }
                }
                // y열
                else {
                    int y = x - n;
                    for (int i = 0; i < n; i++) {
                        B[i][y] ^= 1;
                    }
                }
            }
        }

        int c0 = 0, c1 = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (B[i][j] == 0) {
                    ++c0;
                }
                else {
                    ++c1;
                }
            }
        }

        res = min(res, min(c0, c1) + __builtin_popcountll(bit));
    }



    cout << res << '\n';






    return 0;
}