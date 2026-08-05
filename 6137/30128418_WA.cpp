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
    while (n--) {
        char c; cin>>c; dq.push_back(c);
    }

    string t;

    while (sz(dq)) {
        if (dq.front() == dq.back()) {
            if (sz(dq) <= 3) {
                t.push_back(dq.back());
                dq.pop_back();
            }
            else {
                char c = dq.back(); dq.pop_back(); dq.pop_front();
                t.push_back(c);
                if (dq.back() < dq.front()) {
                    dq.push_front(c);
                }
                else {
                    dq.push_back(c);
                }
            }
        }
        else if (dq.front() < dq.back()) {
            t.push_back(dq.front());
            dq.pop_front();
        }
        else {
            t.push_back(dq.back());
            dq.pop_back();
        }
    }

    for (int i=0; i<sz(t); i+=80) {
        for (int j=i; j<min(sz(t), i+80); j++) cout<<t[j];
        cout<<'\n';
    }


    return 0;
}