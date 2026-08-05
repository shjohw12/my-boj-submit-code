#include<bits/stdc++.h>
#define int __int128_t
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
const int N = 1000000000000000LL;

int pw(int a, int b) {
    if (b==0) return 1;
    if (b==1) return a;
    int p = pw(a, b>>1);
    return p*p*(b&1?a:1);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    long long m; cin>>m;
    int M = m;
    vector<int> prime; prime.pb(2);
    vector<bool> flag(65, 0);
    for (int i=3; i<60; i+=2) {
        if (flag[i]) continue;
        prime.pb(i);
        for (int j=i*i; j<60; j+=i*2) {
            flag[j] = true;
        }
    }
    vector<int> limit(sz(prime));
    for (int i=0; i<sz(prime); i++) {
        int cur = N;
        int cnt = 0;
        while (cur) {
            cur /= prime[i];
            ++cnt;
        }
        limit[i] = cnt;
    }
    vector<pi> res;
    res.pb(mp(m,1)); res.pb(mp(m,m-1));
    for (int it=2; it<=30&&it<=m-1; it++) {
        int le=it+1, ri=m, pos=-1;
        while (le<=ri) {
            bool yes = true;
            int mid = le+ri>>1;
            int val = 1;
            for (int i=0; i<sz(prime); i++) {
                int cnt = 0;
                for (int j=prime[i]; j<=mid; j*=prime[i]) {
                    cnt += mid/j - it/j - (mid-it)/j;
                    if (cnt > limit[i]) {
                        break;
                    }
                }
                if (cnt > limit[i]) {
                    yes = false;
                    break;
                }
                val *= pw(prime[i], cnt);
                if (val > M) {
                    yes = false;
                    break;
                }
            }
            if (yes) {
                if (val == M) pos=mid;
                le=mid+1;
            }
            else {
                ri=mid-1;
            }
        }
        if (pos != -1) {
            res.pb(mp(pos,it)); res.pb(mp(pos,pos-it));
        }
    }
    sort(all(res));
    res.erase(unique(all(res)), res.end());
    for (auto &i : res) {
        long long a = i.x, b = i.y;
        cout<<a<<' '<<b<<'\n';
    }
    return 0;
}