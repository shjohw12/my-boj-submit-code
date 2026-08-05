#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;
using ti = tuple<int,int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,t,p; cin>>n>>t>>p;
    priority_queue<pi, vector<pi>, greater<pi> > used;
    priority_queue<ti, vector<ti>, greater<ti> > unused;
    for (int i=1; i<=t; i++) {
        int st,en; cin>>st>>en;
        st = (st/100-9)*60 + st%100;
        en = (en/100-9)*60 + en%100;
        if (st==en) continue;
        unused.push(mt(st, en-st, i));
    }
    vector<bool> flag(n+5, false);
    int seat[505];
    int res = 0;
    for (int it=0; it<720; it++) {
        while (zmrl(used) && used.top().fi == it) {
            pi cur = used.top(); used.pop();
            flag[seat[cur.se]] = false;
        }
        while (zmrl(unused) && get<0>(unused.top()) == it) {
            auto [st, dif, idx] = unused.top(); unused.pop();
            if (!zmrl(used)) {
                flag[ seat[idx]=1 ] = true;
            }
            else {
                int dif = 0, sit;
                for (int i=1; i<=n; i++) {
                    if (flag[i]) continue;
                    int tmp = n;
                    for (int j=i-1; j>=1; j--) {
                        if (flag[j]) {
                            tmp = min(tmp, abs(i-j));
                            break;
                        }
                    }
                    for (int j=i+1; j<=n; j++) {
                        if (flag[j]) {
                            tmp = min(tmp, abs(i-j));
                            break;
                        }
                    }
                    if (tmp > dif) {
                        dif = tmp;
                        sit = i;
                    }
                }
                flag[ seat[idx] = sit ] = true;
            }
            used.push(mp(st+dif, idx));
        }
        if (!flag[p]) res++;
    }
    cout<<res<<'\n';
    return 0;
}