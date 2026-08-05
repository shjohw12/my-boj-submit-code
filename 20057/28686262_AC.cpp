#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {0,1,0,-1};
const int dy[] = {-1,0,1,0};

int A[505][505];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    int sum = 0;
    for (int i=2; i<=n+1; i++) {
        for (int j=2; j<=n+1; j++) {
            cin>>A[i][j];
            sum += A[i][j];
        }
    }

    bool flag = 0;

    for (int i=(n+1)/2+1, j=(n+1)/2+1, dir=0, step=1;; dir=(dir+1)%4) {
        if (dir%2==0) {
            if (flag) ++step;
            else {
                flag = 1;
            }
        }

        int curstep = step;

        while (curstep--) {
            i += dx[dir], j += dy[dir];

            int cur = A[i][j];

            int left = cur;

            left -= cur/100;
            left -= cur/100;
            left -= 7*cur/100;
            left -= 7*cur/100;
            left -= 2*cur/100;
            left -= 2*cur/100;
            left -= 10*cur/100;
            left -= 10*cur/100;
            left -= 5*cur/100;

            if (dir==0) {

                A[i-1][j+1] += cur/100;
                A[i+1][j+1] += cur/100;
                A[i-1][j] += 7*cur/100;
                A[i+1][j] += 7*cur/100;
                A[i-2][j] += 2*cur/100;
                A[i+2][j] += 2*cur/100;
                A[i-1][j-1] += 10*cur/100;
                A[i+1][j-1] += 10*cur/100;
                A[i][j-2] += 5*cur/100;

                A[i][j-1] += left;
            }
            else if (dir==1) {
                A[i-1][j-1] += cur/100;
                A[i-1][j+1] += cur/100;
                A[i][j-1] += 7*cur/100;
                A[i][j+1] += 7*cur/100;
                A[i][j-2] += 2*cur/100;
                A[i][j+2] += 2*cur/100;
                A[i+1][j-1] += 10*cur/100;
                A[i+1][j+1] += 10*cur/100;
                A[i+2][j] += 5*cur/100;

                A[i+1][j] += left;
            }
            else if (dir==2) {
                A[i-1][j-1] += cur/100;
                A[i+1][j-1] += cur/100;
                A[i-1][j] += 7*cur/100;
                A[i+1][j] += 7*cur/100;
                A[i-2][j] += 2*cur/100;
                A[i+2][j] += 2*cur/100;
                A[i-1][j+1] += 10*cur/100;
                A[i+1][j+1] += 10*cur/100;
                A[i][j+2] += 5*cur/100;

                A[i][j+1] += left;
            }
            else {
                A[i+1][j-1] += cur/100;
                A[i+1][j+1] += cur/100;
                A[i][j-1] += 7*cur/100;
                A[i][j+1] += 7*cur/100;
                A[i][j-2] += 2*cur/100;
                A[i][j+2] += 2*cur/100;
                A[i-1][j-1] += 10*cur/100;
                A[i-1][j+1] += 10*cur/100;
                A[i-2][j] += 5*cur/100;

                A[i-1][j] += left;
            }
            A[i][j] = 0;
            if (i==2 && j==2) break;
        }


        if (i==2 && j==2) break;
    }


    for (int i=2; i<=n+1; i++) {
        for (int j=2; j<=n+1; j++) {
            sum -= A[i][j];
        }
    }

    cout<<sum<<'\n';

    return 0;
}