#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[1010],B[1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;

    for (int i=1; i<=n; i++) {
        cin>>A[i].first>>A[i].second;
    }

    memcpy(B,A,sizeof(B));

    // <내리는, 타는>

    int checked = 0, unchecked = 0;

    int mx = 0;

    for (int i=1,j=1; i<=n; i++) {
        if (unchecked >= A[i].first) {
            mx += A[i].first;
            unchecked -= A[i].first;
        }
        else {
            mx += unchecked;
            A[i].first -= unchecked;
            unchecked = 0;
            checked -= A[i].first;
        }

        unchecked += A[i].second;

        if (i == j && i != n) {
            checked += unchecked;
            unchecked = 0;
            j += k;
        }
    }

    memcpy(A,B,sizeof(B));

    checked = 0, unchecked = 0;
    int mn = 0;

    for (int i=1,j=1; i<=n; i++) {

        if (checked >= A[i].first) {
            checked -= A[i].first;
        }
        else {
            A[i].first -= checked;
            checked = 0;
            mn += A[i].first;
            unchecked -= A[i].first;
        }


        unchecked += A[i].second;

        if (i == j && i != n) {
            checked += unchecked;
            unchecked = 0;
            j += k;
        }
    }

    cout<<mn<<' '<<mx<<'\n';

    return 0;
}