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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int l,w,h; cin>>l>>w>>h;
    int mmin = min(l, min(w, h));
    vector<int> Cnt(20, 0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        Cnt[a] = b;
    }
    int pw[20]; pw[0] = 1;
    for (int i=1; i<=19; i++) pw[i]=pw[i-1]<<1;
    vector<int> res(20, 0);
    int prv = 0;
    for (int i=19; i>=0; i--) {
        if (pw[i] > mmin) continue;
        int a = l/pw[i], b = w/pw[i], c = h/pw[i];
        int num = a*b*c;
        if (num > prv*8) {
            res[i] = min(Cnt[i], num-prv*8);
        }
        prv = prv*8 + res[i];
    }
    int sum = 0, ans = 0;
    for (int i=0; i<=19; i++) {
        sum += pw[i]*pw[i]*pw[i]*res[i];
        ans += res[i];
    }
    cout<<(sum==l*w*h ? ans : -1)<<'\n';
    return 0;
}