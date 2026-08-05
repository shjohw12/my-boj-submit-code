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

    int TC; cin>>TC;
    string s,t;
    for (int tc=1; tc<=TC; tc++) {
        cin>>s>>t;
        cout<<"Case "<<tc<<": ";

        int s1 = count(all(s), '1'), t1 = count(all(t), '1');

        if (s1 > t1) {
            cout<<-1<<'\n';
            continue;
        }

        int d = t1 - s1;

        int res = 0;

        for (int i=0; i<sz(s) && d; i++) {
            if (s[i] == '?') {
                if (t[i] == '1') {
                    --d;
                    ++res;
                    s[i] = '1';
                }
            }
        }

        for (int i=0; i<sz(s) && d; i++) {
            if (s[i] == '?') {
                --d;
                ++res;
                s[i] = '1';
            }
        }

        for (int i=0; i<sz(s); i++) {
            if (s[i] == '?') {
                ++res;
                s[i] = '0';
            }
        }

        for (int i=0; i<sz(s) && d; i++) {
            if (s[i] == '0') {
                if (t[i] == '1') {
                    --d;
                    ++res;
                    s[i] = '1';
                }
            }
        }

        for (int i=0; i<sz(s) && d; i++) {
            if (s[i] == '0') {
                --d;
                ++res;
                s[i] = '1';
            }
        }

        assert(count(all(s), '0') == count(all(t), '0'));

        int unmatch = 0;

        for (int i=0; i<sz(s); i++) {
            if (s[i] ^  t[i]) ++unmatch;
        }

        cout<< res + unmatch / 2 <<'\n';
    }
    return 0;
}