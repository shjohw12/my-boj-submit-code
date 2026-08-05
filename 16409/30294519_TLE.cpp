#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 10010010;

int mindiv[N+5];
int ma[N+5];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        if (ll(i)*i > N) continue;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }

    int a,b,c,d; cin>>a>>b>>c>>d;

    for (int i=a; i<=b; i++) {
        int x = i;
        vector<int> t;
        while (x > 1) {
            int d = mindiv[x];
            while (x%d == 0) x /= d;
            t.push_back(d);
        }

        for (int bit=1; bit<1<<sz(t); bit++) {
            int mul = 1;
            for (int j=0; j<sz(t); j++) {
                if (bit & (1<<j)) {
                    mul *= t[j];
                }
            }
            ++ma[mul];
        }
    }

    ll res = ll(b-a+1) * (d-c+1);

    for (int i=c; i<=d; i++) {
        int x = i;
        vector<int> t;
        while (x > 1) {
            int d = mindiv[x];
            while (x%d == 0) x /= d;
            t.push_back(d);
        }

        for (int bit=1; bit<1<<sz(t); bit++) {
            int mul = 1;
            for (int j=0; j<sz(t); j++) {
                if (bit & (1<<j)) {
                    mul *= t[j];
                }
            }
            if (__builtin_popcount(bit) & 1) {
                res -= ma[mul];
            }
            else {
                res += ma[mul];
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}