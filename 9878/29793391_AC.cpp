#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> T,D;
    while (n--) {
        char type;
        int x; cin>>type>>x;
        if (type == 'T') {
            T.push_back(x);
        }
        else {
            D.push_back(x);
        }
    }

    sort(all(T), greater<int>()); sort(all(D), greater<int>());

    long double t = 0, d = 0;
    int r = 1;

    while (sz(T) || sz(D)) {
        if (sz(D) == 0 || (sz(T) && d + (1/(long double)(r))*(T.back() - t) < D.back())) {
            d += (1/(long double)(r))*(T.back() - t);
            t = T.back(); T.pop_back();
        }
        else {
            t += (D.back() - d) * r;
            d = D.back(); D.pop_back();
        }
        ++r;
    }

    t += (1000-d) * r;
    cout<<int(round(t))<<'\n';

    return 0;
}