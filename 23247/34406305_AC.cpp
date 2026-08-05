#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int pf[305][305];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> pf[i][j];
            pf[i][j] += pf[i - 1][j] + pf[i][j - 1] - pf[i - 1][j - 1];
        }
    }

    int res = 0;

    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= m; y++) {

            for (int xx = x; xx <= n; xx++) {
                for (int yy = y; yy <= m; yy++) {

                    int area = pf[xx][yy] - pf[xx][y - 1] - pf[x - 1][yy] + pf[x - 1][y - 1];
                    if (area == 10) {
                        ++res;
                    }
                    if (area >= 10) {
                        break;
                    }

                }
            }


        }
    }


    cout << res << '\n';





    return 0;
}