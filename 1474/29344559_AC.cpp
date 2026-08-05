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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    vector<string> v(n);
    int len = 0;
    for (auto &i : v) {
        cin>>i;
        len += sz(i);
    }
    if ((m - len)%(n - 1) == 0) {
        int x = (m - len) / (n - 1);
        string t = string(x, '_');
        string res = v[0];
        for (int i=1; i<n; i++) {
            res += t + v[i];
        }
        cout<<res<<'\n';
        return 0;
    }

    auto is_lower = [](char x) {
        if (x >= 'a') return true;
        return false;
    };

    int x,y;

    // x 최대
    if (is_lower(v[1][0])) {
        for (int i=0;; i++) {
            if (m - len - i*(n-1) < 0) break;
            if (m - len - i*(n-1) <= n-1) {
                x = i;
                y = m - len - i*(n-1);
            }
        }
    }
    // x 최소
    else {
        for (int i=0;; i++) {
            if (m - len - i*(n-1) <= n-1) {
                x = i;
                y = m - len - i*(n-1);
                break;
            }
        }
    }

    int Short = n-1-y;
    int Long = y;

    string res = v[0];
    for (int i=1; i<n; i++) {
        if (Short == 0) {
            res += string(x+1, '_') + v[i];
        }
        else if (Long == 0) {
            res += string(x, '_') + v[i];
        }
        else {
            if (is_lower(v[i][0])) {
                res += string(x+1, '_') + v[i];
                --Long;
            }
            else {
                res += string(x, '_') + v[i];
                --Short;
            }
        }
    }
    cout<<res<<'\n';

    return 0;
}