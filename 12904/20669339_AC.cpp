#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;


int main() {
    string a, b;
    cin >> a >> b;
    string c = b;
    stack <bool> s;
    while (c.size() > a.size()) {
        if (c.back() == 'A') {
            s.push(true);
            c.pop_back();
        }
        else if (c.back() == 'B') {
            s.push(false);
            c.pop_back();
            reverse(c.begin(), c.end());
        }
        else {
            cout << 0;
            return 0;
        }
    }
    while (!s.empty()) {
        if (s.top()) a += 'A';
        else {
            reverse(a.begin(), a.end());
            a += 'B';
        }
        s.pop();
    }
    cout << (a == b) ? 1 : 0;
    return 0;
}