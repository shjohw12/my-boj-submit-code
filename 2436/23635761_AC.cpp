#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int gcd(int x, int  y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int g,l; cin>>g>>l;

    int d = l/g;

    int p = 1;

    for (int i=2; i*i<=d; i++) {
        if (d%i == 0 && gcd(i, d/i) == 1) p=i;
    }

    cout << g*p << ' ' << g*d/p << '\n';
    return 0;
}