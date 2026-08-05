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

int x,y;

int eea(int a, int b) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b);
    y = x-(x=y)*(a/b);
    return g;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,a; cin>>n>>a;
    int g = eea(a,n);
    if (g != 1) {
        cout<<n-a<<' '<<-1<<'\n';
        return 0;
    }
    cout<<n-a<<' '<<(x+n)%n<<'\n';
    return 0;
}