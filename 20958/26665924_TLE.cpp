#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
// #define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int pw(int a, int b) {
    int ret = 1;
    for (; b; b>>=1, a*=a) {
        if (b&1) {
            b^=1;
            ret*=a;
        }
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    int A[50050];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        if (A[i]%7 || A[i]%49==0) {
            cout<<-1<<'\n';
            return 0;
        }
        A[i]/=7;
    }
    vector<int> v(n+5, 1);
    long long ddiv = 1;
    int res = 0;
    for (int i=1; i<=n; i++) {
        ddiv /= v[i];
        int a = A[i];
        int d = ddiv;
        int cur = 1;
        for (int j=2; j*j<=a; j++) {
            if (a%j) continue;
            int acnt=0;
            while (a%j==0) {
                a/=j;
                ++acnt;
            }
            int dcnt = 0;
            while (d%j==0) {
                d/=j;
                ++dcnt;
            }
            int dif = acnt - dcnt;
            if (dif > 0) {
                res += dif;
                cur*=pw(j,dif);
            }
        }
        if (a > 1) {
            if (d%a) {
                ++res;
                cur*=a;
            }
        }
        ddiv *= cur;
        if (m+i <= n) v[m+i] = cur;
    }
    cout<<res<<'\n';
    return 0;
}