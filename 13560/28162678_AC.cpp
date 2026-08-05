#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    int sum = 0;
    for (int i=1; i<=n; i++) {
        sum += A[i];
        if (sum < i*(i-1)/2) {
            cout<<-1<<'\n';
            return 0;
        }
    }
    cout<<(sum == n*(n-1)/2 ? 1 : -1)<<'\n';
    return 0;
}