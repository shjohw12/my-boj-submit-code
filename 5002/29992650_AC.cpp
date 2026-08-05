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

    int x; cin>>x;
    string s; cin>>s;

    int n = sz(s);

    int m = 0, w = 0;

    bool sw = 0;

    for (int i=0; i<n; i++) {
        if (sw || i == n-1) {
            s[i] == 'W' ? w++ : m++;
            if (abs(m - w) > x) {
                --w;
                break;
            }
            sw = 0;
            continue;
        }

        if (m == w) {
            s[i] == 'W' ? w++ : m++;
        }
        else if ( (m > w && s[i] == 'W') || (w > m && s[i] == 'M') ) {
            s[i] == 'W' ? w++ : m++;
        }
        else {
            sw = 1;
            swap(s[i], s[i+1]);
            --i;
        }
    }

    cout<<w+m<<'\n';

    return 0;
}