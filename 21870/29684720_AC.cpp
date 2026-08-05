#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[200200];
int rgcd[20][200200];

int rgcdq(int le, int ri) {
    int x = __lg(ri-le);
    return gcd(rgcd[x][le], rgcd[x][ri-(1<<x)+1]);
}

int getans(int le, int ri) {
    if (le == ri) return A[le];
    int mid = (le+ri-1)/2;
    return max(rgcdq(le, mid) + getans(mid+1, ri), getans(le, mid) + rgcdq(mid+1, ri));
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        rgcd[0][i] = A[i];
    }

    for (int i=1; i<20; i++) {
        for (int j=1; j+(1<<i)-1<=n; j++) {
            rgcd[i][j] = gcd(rgcd[i-1][j], rgcd[i-1][j+(1<<i-1)]);
        }
    }

    cout<<getans(1,n)<<'\n';

    return 0;
}