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
const int inf = 1e9;

int pw[21];
map<int,int> box;
bool flag;

int f(int l, int w, int h) {
    if (l*w*h==0 || flag) return 0;
    int mmin = min(l, min(w, h));
    auto it = box.upper_bound(mmin);
    if (it == box.begin()) {
        flag = true;
        return 0;
    }
    int cur = (--it)->fi;
    if (!--it->se) box.erase(it);
    return f(l,w,h-cur)+f(l-cur,w,cur)+f(cur,w-cur,cur)+1;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    pw[0]=1;
    for (int i=1; i<=20; i++) pw[i]=pw[i-1]<<1;
    int l,w,h; cin>>l>>w>>h;
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        box[pw[a]] = b;
    }
    int r = f(l,w,h);
    cout<<(flag?-1:r)<<'\n';
    return 0;
}