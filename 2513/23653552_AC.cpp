#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k,sc; cin>>n>>k>>sc;

    priority_queue<pii> maxh;
    priority_queue<pii, vector<pii>, greater<pii> > minh;

    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        if (a<sc) minh.push({a,b});
        else maxh.push({a,b});
    }

    int res = 0;

    int prv = 0;
    while (zmrl(minh)) {

        while (prv && zmrl(minh)) {
            pii cur = minh.top(); minh.pop();

            if (cur.se > prv) {
                cur.se -= prv;
                prv = 0;
                minh.push(cur);
            }
            else {
                prv -= cur.se;
            }
        }

        if (!zmrl(minh)) break;

        res += (minh.top().se+k-1)/k*(sc-minh.top().fi)*2;
        prv = minh.top().se%k ? k-minh.top().se%k : 0;
        minh.pop();
    }


    prv = 0;

    while (zmrl(maxh)) {

        while (prv && zmrl(maxh)) {
            pii cur = maxh.top(); maxh.pop();

            if (cur.se > prv) {
                cur.se -= prv;
                prv = 0;
                maxh.push(cur);
            }
            else {
                prv -= cur.se;
            }
        }

        if (!zmrl(maxh)) break;

        res += (maxh.top().se+k-1)/k*(maxh.top().fi-sc)*2;
        prv = maxh.top().se%k ? k-maxh.top().se%k : 0;
        maxh.pop();
    }

    cout << res << '\n';


    return 0;
}