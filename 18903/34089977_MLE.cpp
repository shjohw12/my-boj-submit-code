#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e6) + 3;

int A[1001001];

int K, r;

using Z = array<array<int, 3001>, 10>;

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}

Z solve(int le, int ri) {
    Z ret;
    fill(&ret[0][0], &ret[0][0] + 3001 * 10, 0);

    if (le == ri) {
        ret[0][0] = ret[1][A[le]] = 1;
        // cerr << le << ' ' << ri << endl;

        // for (int i = 0; i <= K; i++) {
        //     for (int j = 0; j < r; j++) {
        //         cerr << ret[i][j] << ' ';
        //     }
        //     cerr << '\n' << endl;
        // }
        return ret;
    }


    int mid = (le + ri) / 2;
    Z lret = solve(le, mid);
    Z rret = solve(mid + 1, ri);


    for (int i = 0; i <= K; i++) {
        for (int j = 0; i + j <= K; j++) {
            for (int k = 0; k < r; k++) {
                for (int l = 0; l < r; l++) {
                    add(ret[i + j][(k + l) % r], lret[i][k] * rret[j][l] % mod);
                }
            }
        }
    }

    // cerr << le << ' ' << ri << endl;

    // for (int i = 0; i <= K; i++) {
    //     for (int j = 0; j < r; j++) {
    //         cerr << ret[i][j] << ' ';
    //     }
    //     cerr << '\n' << endl;
    // }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n >> K >> r;

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        A[i] %= r;
    }

    Z res = solve(1, n);

    cout << res[K][0] << '\n';



    return 0;
}