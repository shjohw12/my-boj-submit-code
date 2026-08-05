#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int A[55][55];
int psum[55][55];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            cin>>A[i][j];
            psum[i][j] = psum[i-1][j]+psum[i][j-1]-psum[i-1][j-1]+A[i][j];
        }
    }

    int res = 0;

    for (int i=1; i<n; i++) {
        for (int j=1; j<n; j++) {
            map<int,int> Cnt;

            for (int ii=0; ii<i; ii++) {
                for (int jj=0; jj<j; jj++) {
                    ++Cnt[psum[i][j]-psum[ii][j]-psum[i][jj]+psum[ii][jj]];
                }
            }

            for (int ii=i+1; ii<=n; ii++) {
                for (int jj=j+1; jj<=n; jj++) {
                    res += Cnt[psum[ii][jj]-psum[i][jj]-psum[ii][j]+psum[i][j]];
                }
            }

            Cnt.clear();

            for (int ii=0; ii<i; ii++) {
                for (int jj=j+1; jj<=n; jj++) {
                    ++Cnt[psum[i][jj]-psum[ii][jj]-psum[i][j]+psum[ii][j]];
                }
            }

            for (int ii=i+1; ii<=n; ii++) {
                for (int jj=0; jj<j; jj++) {
                    res += Cnt[psum[ii][j]-psum[ii][jj]-psum[i][j]+psum[i][jj]];
                }
            }

        }
    }

    cout << res<< '\n';


    return 0;
}