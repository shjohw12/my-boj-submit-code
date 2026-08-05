#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int fact[25];
    fact[0] = 1;
    for (int i=1; i<=n; i++) fact[i]=fact[i-1]*i;

    int type; cin>>type;

    if (type == 1) {

        int k; cin>>k;


        int Flag[21];
        for (int i=1; i<=n; i++) Flag[i] = false;

        for (int i=1; i<=n; i++) {

            int th = 1;

            for (int j=0;; j++) {
                if (k >= fact[n-i]*j + 1 && k <= fact[n-i]*(j+1)) {
                    th += j;
                    break;
                }
            }

            k -= fact[n-i]*(th-1);

            for (int j=1;; j++) {
                if (!Flag[j]) {
                    if (!--th) {
                        Flag[j] = true;
                        cout << j << ' ';
                        break;
                    }
                }
            }


        }

        return 0;

    }

    int A[25];
    bool Flag[25];

    for (int i=1; i<=n; i++) {
        cin>>A[i];
        Flag[i] = false;
    }

    int res = 1;

    for (int i=1; i<=n; i++) {

        int cur = A[i];

        int th = 0;

        for (int j=1;; j++) {
            if (!Flag[j]) {
                if (cur == j) {
                    Flag[j] = true;
                    res += fact[n-i]*th;
                    break;
                }
                th++;
            }
        }
    }

    cout << res << '\n';



    return 0;
}