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

int psum[1101101];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b,n; cin>>a>>b>>n;
    vector<int> v(a+b+5, 0);
    for (int i=2; i<=a+b; i++) {
        for (int j=i*2; j<=a+b; j+=i) {
            ++v[j];
        }
        int cnt = n;
        int x = 1;
        while (cnt--) {
            x*=i;
            if (x > a+b) continue;
        }
        for (int j=x; j<=a+b; j+=x) {
            --v[j];
        }
    }
    psum[1] = 0;
    for (int i=2; i<=a+b; i++) psum[i]=psum[i-1]+v[i];
    cout<<psum[a+b]-psum[a-1]<<'\n';
    return 0;
}