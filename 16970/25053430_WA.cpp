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

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    int res = 0;
    for (int i=0; i<=n; i++) {
        for (int j=0; j<=m; j++) {
            for (int it=0; it<=n; it++) {
                for (int jt=0; jt<=m; jt++) {
                    if (i==it && j==jt) continue;
                    int x = abs(i-it);
                    int y = abs(j-jt);
                    if (!x && y+1 == k)  {
                        res++;
                        continue;
                    }
                    if (!y && x+1 == k) {
                        res++;
                        continue;
                    }
                    int g = gcd(x, y);
                    int cnt = 1;
                    for (int i=1; i*i<=g; i++) {
                        if (g%i) continue;
                        if (i*i == g) cnt++;
                        else cnt+=2;
                    }
                    if (cnt == k) res++;
                }
            }
        }
    }
    cout<<res/2<<'\n';
    return 0;
}