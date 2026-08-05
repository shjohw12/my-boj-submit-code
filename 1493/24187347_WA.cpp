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
int res=0;

void f(int l, int w, int h) {
    if (res<0 || l*w*h==0) return;
    if (!zmrl(box)) {
        res=-1;
        return;
    }
    int mmin = min(l, min(w, h));
    auto it = box.upper_bound(mmin);
    if (it == box.begin()) {
        res=-1;
        return;
    }
    int cur = (--it)->fi;
    if (!--it->se) box.erase(it);
    res++;
    f(l-cur,cur,h);
    f(cur,cur,h-cur);
    f(l,w-cur,h);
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
    f(l,w,h);
    cout<<res<<'\n';
    return 0;
}