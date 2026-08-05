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

    while (zmrl(minh)) {
        int left = k;
        res += (sc-minh.top().fi)<<1;

        while (left && zmrl(minh)) {
            pii cur = minh.top();
            minh.pop();


            if (cur.se <= left) {
                left -= cur.se;
                minh.pop();
            }

            else {
                left = 0;
                cur.se -= left;
                minh.push(cur);
            }

        }

    }



    while (zmrl(maxh)) {
        int left = k;
        res += (maxh.top().fi-sc)<<1;

        while (left && zmrl(maxh)) {
            pii cur = maxh.top();
            maxh.pop();


            if (cur.se <= left) {
                left -= cur.se;
            }

            else {
                left = 0;
                cur.se -= left;
                maxh.push(cur);
            }

        }

    }

    cout << res << '\n';


    return 0;
}