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
    int A[55];
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    int m; cin>>m;
    int B[10010];
    for (int i=1; i<=m; i++) cin>>B[i];
    sort(B+1, B+m+1);

    if (B[m] > A[n]) {
        cout << -1 << '\n';
        return 0;
    }


    int le=1, ri=m, res;

    while (le<=ri) {
        int mid=(le+ri)/2;

        int curidx=1, cursec=0;

        int i=1;
        for (; i<=m && curidx<=n;) {
            if (B[i] <= A[curidx]) {
                if (++cursec == mid) {
                    curidx++;
                    cursec=0;
                }
                i++;
            }
            else {
                curidx++;
                cursec=0;
            }
        }
        if (i>m) {
            res=mid;
            ri=mid-1;
        }
        else le=mid+1;
    }

    cout << res << '\n';

    return 0;
}