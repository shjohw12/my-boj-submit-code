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
const int mod = 100003;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; char A[200200]; cin>>n>>(A+1);
    assert(strlen(A+1) == n);
    int le=1, ri=n, res=0;
    set<int> flag;
    while (le<=ri) {
        int mid = le+ri>>1;
        flag.clear();
        int hash = 0, exp = 1;
        for (int i=1; i<=mid; i++) {
            hash += A[mid+1-i]*exp%mod;
            if (hash >= mod) hash -= mod;
            if (i<mid) {
                exp=exp*31%mod;
            }
        }
        bool yes = false;
        for (int i=1; i<=n-mid+1; i++) {
            if (i > 1) {
                hash = 31*(hash - A[i-1]*exp%mod) + A[i+mid-1];
                hash = hash%mod;
                if (hash<0) hash+=mod;
            }
            if (flag.count(hash)) {
                yes = true;
                break;
            }
            flag.insert(hash);
        }
        if (yes) {
            res=mid;
            le=mid+1;
        }
        else {
            ri=mid-1;
        }
    }
    cout<<res<<'\n';
    return 0;
}