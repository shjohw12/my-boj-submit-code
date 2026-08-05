#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



char C[30];
int A[30];


int solve(int n, int rev) {
    bool bb = A[n] == 1 || C[n] == 'G' || (rev && C[n] == 'B') || (rev == 0 && C[n] == 'R');

    if (n == 1) {
        if (bb) {
            return A[1];
        }
        return 2 * A[1] - 1;
    }


    if (bb) {
        int ret = solve(n - 1, 1) + A[n];

        for (int i = n - 1, j = 1; i >= 1; i--, j *= 2) {
            ret += j * A[i];
        }

        return ret;
    }

    int ret = solve(n - 1, 0) + 2 * A[n];

    for (int i = n - 1, j = 1; i >= 1; i--, j *= 2) {
        ret += 2 * j * A[i];
    }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> C[i] >> A[i];
    }

    cout << solve(n, 0) << '\n';




    return 0;
}