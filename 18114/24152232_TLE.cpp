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
    multiset<int> s;
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (A[i]+A[j]==c) {
                cout<<1<<'\n';
                return 0;
            }
            s.insert(A[i]+A[j]);
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) {
            s.erase(s.find(A[i]+A[j]));
            if (s.count(c-A[i]-A[j])) {
                cout<<1<<'\n';
                return 0;
            }
        }
    }

    cout<<0<<'\n';

    return 0;
}