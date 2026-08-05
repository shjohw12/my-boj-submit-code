#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct tree {
    int x,y,w;
};

tree T[45];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;

    vector<int> xzip(n), yzip(n);

    for (int i=1; i<=n; i++) {
        cin>>T[i].x>>T[i].y>>T[i].w;
        xzip[i-1] = T[i].x;
        yzip[i-1] = T[i].y;
    }

    vector<pi> v;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            v.push_back(pi(xzip[i], yzip[j]));
        }
    }

    int res = n-1;

    for (int i=0; i<sz(v); i++) {

        for (int j=i+1; j<sz(v); j++) {
            int xmn = min(v[i].x, v[j].x);
            int xmx = max(v[i].x, v[j].x);
            int ymn = min(v[i].y, v[j].y);
            int ymx = max(v[i].y, v[j].y);

            int cost = 0;
            int cnt = 0;

            vector<int> v;

            for (int k=1; k<=n; k++) {
                if (xmn > T[k].x || T[k].x > xmx) {
                    cost += T[k].w;
                    ++cnt;
                    continue;
                }
                if (ymn > T[k].y || T[k].y > ymx) {
                    cost += T[k].w;
                    ++cnt;
                    continue;
                }
                v.push_back(T[k].w);
            }

            sort(all(v), greater<int>());

            for (int i=1; i<sz(v); i++) v[i] += v[i-1];

            int x = xmx - xmn;
            int y = ymx - ymn;
            int area = 2*x + 2*y;
            // if (x == 0) {
            //     area = y;
            // }
            // else if (y == 0) {
            //     area = x;
            // }
            // else {
            //     area = 2*x + 2*y;
            // }

            if (cost >= area) {
                res = min(res, cnt);
            }
            else {
                int idx = lower_bound(all(v), area - cost) - v.begin();
                res = min(res, cnt+idx+1);
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}