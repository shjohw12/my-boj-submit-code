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
const int N = 1e8+1;

bitset<N> s;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,c; cin>>n>>c;
    int A[5050];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        if (A[i]==c) {
            cout<<1<<'\n';
            return 0;
        }
    }
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (A[i]+A[j]==c) {
                cout<<1<<'\n';
                return 0;
            }
        }
    }
    if (n<=2) {
        cout<<0<<'\n';
        return 0;
    }
    if (A[n-1]+A[n]<N) s[A[n-1]+A[n]] = true;

    for (int i=n-3; i>=1; i--) {
        if (c-A[i]>0 && s[c-A[i]]) {
            cout<<1<<'\n';
            return 0;
        }
        for (int j=i+1; j<=n; j++) {
            if (A[i]+A[j]<N) s[A[i]+A[j]] = true;
        }
    }
    cout<<0<<'\n';

    return 0;
}