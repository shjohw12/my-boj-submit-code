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


    while (1) {
        string s; cin>>s;
        if (s == ".") break;

        bool b = 0;
        string buf;
        vector<string> s1,s2;
        multiset<string> v1,v2;

        for (auto i : s) {
            if (i == '\"') {
                if (b) {
                    v1.insert(buf);
                }
                else {
                    s1.push_back(buf);
                }
                buf.clear();
                b ^= 1;
            }
            else buf.push_back(i);
        }

        if (sz(buf)) {
            s1.push_back(buf);
            buf.clear();
        }

        cin>>s;

        for (auto i : s) {
            if (i == '\"') {
                if (b) {
                    v2.insert(buf);
                }
                else {
                    s2.push_back(buf);
                }
                buf.clear();
                b ^= 1;
            }
            else buf.push_back(i);
        }

        if (sz(buf)) {
            s2.push_back(buf);
            buf.clear();
        }

        if (s1 != s2 || sz(v1) != sz(v2)) {
            cout<<"DIFFERENT"<<'\n';
            continue;
        }

        for (auto i : v1) {
            auto it = v2.find(i);
            if (it != v2.end()) v2.erase(it);
        }

        if (sz(v2) == 0) cout<<"IDENTICAL"<<'\n';
        else if (sz(v2) == 1) cout<<"CLOSE"<<'\n';
        else cout<<"DIFFERENT"<<'\n';

    }


    return 0;
}