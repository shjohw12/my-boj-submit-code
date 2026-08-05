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

    deque<char> dq;
    string s; cin>>s;
    dq.insert(dq.end(), all(s));

    deque<char> tmp = dq;

    string mx;

    int x = 0;

    while (sz(dq)) {
        if (dq.front() == 'K') {
            mx.push_back('5');
            mx.insert(mx.end(), x, '0');
            x = 0;
        }
        else {
            ++x;
        }
        dq.pop_front();
    }

    if (x) {
        mx.push_back('1');
        mx.insert(mx.end(), x-1, '0');
    }

    string mn;

    swap(tmp, dq);

    x = 0;

    while (sz(dq)) {
        if (dq.front() == 'K') {
            if (x) {
                mn.push_back('1');
                mn.insert(mn.end(), x-1, '0');
            }
            x = 0;
            mn.push_back('5');
        }
        else {
            ++x;
        }
        dq.pop_front();
    }

    if (x) {
        mn.push_back('1');
        mn.insert(mn.end(), x-1, '0');
    }

    cout<<mx<<'\n'<<mn<<'\n';

    return 0;
}