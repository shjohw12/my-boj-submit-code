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
    deque<char> dq;

    for (int i=1; i<=n; i++) {
        char c; cin>>c; dq.push_back(c);
    }

    string t;

    while (sz(dq)) {
        if (sz(dq) > 3 && dq.front() == dq.back()) {
            string tmp;
            char c = dq.back();
            while (sz(dq) >= 2 && dq.front() == dq.back() && dq.front() <= c) {
                tmp.push_back(dq.back());
                dq.pop_back(); dq.pop_front();
            }
            if (sz(dq) == 0) {
                t += tmp; t += tmp;
            }
            else if (sz(dq) == 1) {
                t += tmp;
                while (sz(tmp)) {
                    dq.push_back(tmp.back()); tmp.pop_back();
                }
            }
            else {
                if (dq.front() == dq.back()) {
                    t += tmp;
                    while (sz(tmp)) {
                        dq.push_back(tmp.back()); tmp.pop_back();
                    }
                }
                else {
                    if (dq.front() < dq.back()) {
                        t += tmp;
                        while (sz(tmp)) {
                            dq.push_back(tmp.back()); tmp.pop_back();
                        }
                    }
                    else {
                        t += tmp;
                        while (sz(tmp)) {
                            dq.push_front(tmp.back()); tmp.pop_back();
                        }
                    }
                }
            }
        }
        else if (dq.front() < dq.back()) {
            t.push_back(dq.front()); dq.pop_front();
        }
        else {
            t.push_back(dq.back()); dq.pop_back();
        }
    }

    for (int i=0; i<sz(t); i+=80) {
        for (int j=i; j<min(sz(t), i+80); j++) cout<<t[j];
        cout<<'\n';
    }

    return 0;
}