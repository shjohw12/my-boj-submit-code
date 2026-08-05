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

    string s; cin>>s>>s;
    int val = 0;
    char mode = 0;
    int tmp = 0;
    bool no_output = 1;
    for (auto i : s) {
        if (i >= '0' && i <= '9') {
            tmp = tmp*10 + (i-'0');
        }
        else {
            if (mode == 0) val = tmp;
            else if (mode == 'S') val -= tmp;
            else if (mode == 'M') val *= tmp;
            else if (mode == 'U') val /= tmp;
            else if (mode == 'P') val += tmp;
            tmp = 0;
            if (i == 'C') {
                no_output = 0;
                cout<<val<<' ';
            }
            mode = i;
        }
    }

    if (no_output) cout<<"NO OUTPUT"<<'\n';
    else cout<<'\n';

    return 0;
}