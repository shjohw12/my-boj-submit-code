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

    string s; cin>>s;

    s.push_back('.');
    int n = sz(s);

    int cnt = 0;
    for (int i=0; i<n; i++) {
        if (s[i] == '.') {
            if (cnt & 1) {
                cout<<-1<<'\n';
                return 0;
            }
            if (cnt%4 == 0) {
                for (int j=i-1; cnt; j--, cnt--) {
                    s[j] = 'A';
                }
            }
            else {
                s[i-1] = 'B';
                s[i-2] = 'B';
                cnt -= 2;
                for (int j=i-3; cnt; j--, cnt--) {
                    s[j] = 'A';
                }
            }
            cnt = 0;
        }
        else {
            ++cnt;
        }
    }
    s.pop_back();
    cout<<s<<'\n';

    return 0;
}