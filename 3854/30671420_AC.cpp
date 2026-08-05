#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi operator-(pi l, pi r) {
    return pi(l.first - r.first, l.second - r.second);
}

int operator/(pi l, pi r) {
    return l.first * r.second - l.second * r.first;
}

int ccw(pi x, pi y, pi z) {
    int d = (y-x) / (z-x);
    return d < 0 ? -1 : d > 0;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    while (1) {
        int a,b,c; cin>>a>>b>>c;
        if (a + b + c == 0) break;
        vector<pi> v(1, pi(a, b));
        cin>>a>>b>>c;
        v.push_back(pi(a, b));
        cin>>a>>b>>c;
        v.push_back(pi(a, b));

        sort(all(v));
        v.erase(unique(all(v)), v.end());

        cin>>a>>b>>c;
        pi x = pi(a, b);

        if (sz(v) == 1) {
            cout<<(v[0] == x ? "YES" : "NO")<<'\n';
        }
        else if (sz(v) == 2) {
            cout<<(ccw(v[0],v[1],x) == 0 && v[0] < x && x < v[1] ? "YES" : "NO")<<'\n';
        }
        else {
            if (ccw(v[0],v[1],v[2]) == 0) {
                cout<<(ccw(v[0],v[1],x) == 0 && v[0] < x && x < v[2] ? "YES" : "NO")<<'\n';
            }
            else {
                a = ccw(v[0],v[1],x), b = ccw(v[1],v[2],x), c = ccw(v[2],v[0],x);
                if (a*b*c == 0) cout<<"NO"<<'\n';
                else cout<<(a==b && b==c && c==a ? "YES" : "NO")<<'\n';
            }
        }
    }



    return 0;
}