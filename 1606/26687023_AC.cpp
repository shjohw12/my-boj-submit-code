#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int a,b; cin>>a>>b;
    if (a==0 && b==0) {
        cout<<1<<'\n';
        return 0;
    }
    int k = max({abs(a), abs(b), abs(a+b)});
    int res = 2 + k*(k-1)*3;
    for (int i=k-1,j=1; mp(i,j)!=mp(a,b); ++res) {
        if (i==k && j==0) {
            ++j; ++k;
        }
        else if (i==-k && j==k) {
            --j;
        }
        else if (i<=0 && j==k) {
            --i;
        }
        else if (i==-k && j==0) {
            ++i; --j;
        }
        else if (i==-k && j>0) {
            --j;
        }
        else if (i==0 && j==-k) {
            ++i;
        }
        else if (i<0 && j<0) {
            ++i; --j;
        }
        else if (i==k && j==-k) {
            ++j;
        }
        else if (i>0 && j==-k) {
            ++i;
        }
        else if (i==k && j<0) {
            ++j;
        }
        else {
            --i; ++j;
        }
    }
    cout<<res<<'\n';
    return 0;
}