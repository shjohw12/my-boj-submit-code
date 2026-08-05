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
    int k; cin>>k;
    char A[100100]; cin>>(A+1);
    int n = strlen(A+1);
    vector<int> Cnt(26, 0);
    int lp=1, rp=0;
    int cnt = 0;
    int res = 1;
    while (rp<=n) {
        if (cnt <= k) {
            res = max(res, rp-lp+1);
            ++rp;
            if (++Cnt[A[rp]-'a'] == 1) ++cnt;
        }
        else {
            if (!--Cnt[A[lp]-'a']) --cnt;
            ++lp;
        }
    }
    cout<<res<<'\n';
    return 0;
}