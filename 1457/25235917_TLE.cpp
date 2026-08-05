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
    int a,b,n; cin>>a>>b>>n;
    vector<int> v(a+b+5, 0);
    for (int i=2; i<=a+b; i++) {
        for (int j=max(i*2, (a+i-1)/i*i); j<=a+b; j+=i) {
            ++v[j];
        }
        int x = i;
        for (int j=1; j<n&&x<=a+b; j++) {
            x*=i;
        }
        if (x>a+b) continue;
        for (int j=(x+i-1)/i*i; j<=a+b; j+=x) {
            --v[j];
        }
    }
    int res = v[a];
    for (int i=a+1; i<=a+b; i++) {
        res += v[i];
    }
    cout<<res<<'\n';
    return 0;
}