#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int A[1010];
    while (1) {
        int n; cin>>n;
        if (!n) break;
        for (int i=1; i<=n; i++) cin>>A[i];
        if (n<=3) {
            cout<<"no solution"<<'\n';
            continue;
        }
        sort(A+1, A+n+1);
        multiset<int> s;
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                s.insert(A[i]+A[j]);
            }
        }
        bool flag = false;
        for (int i=n; i>=1&&!flag; i--) {
            for (int j=1; j<=n&&!flag; j++) {
                if (i==j) continue;
                int x = A[i]-A[j];
                if (s.count(x)) {
                    if (A[i]+A[j] == x) {
                        if (s.count(x) >= 2) {
                            cout<<A[i]<<'\n';
                            flag = true;
                            break;
                        }
                    }
                    int cnt = (*lower_bound(A+1, A+n+1, x-A[i]) == x-A[i]) + (*lower_bound(A+1, A+n+1, x-A[j]) == x-A[j]);
                    if (s.count(x) > cnt) {
                        cout<<A[i]<<'\n';
                        flag = true;
                        break;
                    }
                }
            }
        }
        if (!flag) {
            cout<<"no solution"<<'\n';
        }
    }
    return 0;
}