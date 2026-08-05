#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int tc=1;;tc++) {
        int n; cin>>n;
        if (n == 0) break;
        cout<<"Floor #"<<tc<<'\n';
        pi ve = pi(minf, inf);
        pi ho = ve;

        int px,py; cin>>px>>py;
        while (--n) {
            int x,y; cin>>x>>y;
            if (px == x) {
                if (y > py) {
                    ho.first = max(ho.first, x);
                }
                else {
                    ho.second = min(ho.second, x);
                }
            }
            else {
                if (x > px) {
                    ve.second = min(ve.second, y);
                }
                else {
                    ve.first = max(ve.first, y);
                }
            }

            px = x, py = y;
        }
        cout<<"Surveillance is "<<(ve.first <= ve.second && ho.first <= ho.second ? "possible." : "impossible.")<<"\n\n";
    }



    return 0;
}