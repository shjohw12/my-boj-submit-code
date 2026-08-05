#include<iostream>
#include<cstdlib>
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
    int n,L; cin>>n>>L;
    int A[105][105];
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }

    int res = 0;

    for (int i=1; i<=n; i++) {

        int j=1;

        bool down = false;

        while (j<n) {
            if (j>n-L) {
                if (A[i][j]==A[i][j+1]) {
                    j++;
                    continue;
                }
                else break;
            }
            if (A[i][j] != A[i][j+1]) {
                if (abs(A[i][j+1]-A[i][j]) >= 2) break;
                if (A[i][j] > A[i][j+1]) {
                    bool flag = true;
                    for (int k=2; k<=L && flag; k++) {
                        if (A[i][j+k] != A[i][j+k-1]) flag = false;
                    }
                    if (flag) {
                        down = true;
                        j+=L;
                    }
                    else break;
                }
                else {
                    if (L>1 || down) break;
                    else {
                        down = false;
                        j++;
                    }
                }
            }
            else {
                bool flag = true;
                if (A[i][j+L] != A[i][j]+1) flag = false;
                if (flag) {
                    for (int k=1; k<L && flag; k++) {
                        if (A[i][j+k] != A[i][j+k-1]) flag = false;
                    }
                }
                if (flag) {
                    if (down) break;
                    j+=L;
                    down = false;
                }
                else {
                    j++;
                    down = false;
                }
            }
        }



        if (j==n) {
            // printf("garo%lld\n", i);
            res++;
        }
    }


    for (int j=1; j<=n; j++) {


        int i=1;

        bool down = false;

        while (i<n) {
            if (i>n-L) {
                if (A[i][j]==A[i+1][j]) {
                    i++;
                    continue;
                }
                else break;
            }
            if (A[i][j] != A[i+1][j]) {
                if (abs(A[i+1][j]-A[i][j]) >= 2) break;
                if (A[i][j] > A[i+1][j]) {
                    bool flag = true;
                    for (int k=2; k<=L && flag; k++) {
                        if (A[i+k][j] != A[i+k-1][j]) flag = false;
                    }
                    if (flag) {
                        down = true;
                        i+=L;
                    }
                    else break;
                }
                else {
                    if (L>1 || down) break;
                    else {
                        down = false;
                        i++;
                    }
                }
            }
            else {
                bool flag = true;
                if (A[i+L][j] != A[i][j]+1) flag = false;
                if (flag) {
                    for (int k=1; k<L && flag; k++) {
                        if (A[i+k][j] != A[i+k-1][j]) flag = false;
                    }
                }
                if (flag) {
                    if (down) break;
                    i+=L;
                    down = false;
                }
                else {
                    i++;
                    down = false;
                }
            }

        }


        if (i==n) {
            // printf("sero%lld\n", j);
            res++;
        }
    }


    cout << res << '\n';

    return 0;
}