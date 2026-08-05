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
const int N = 1e7;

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

int mindiv[N+5];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        if (1LL*i*i > N) continue;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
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
        while (a > 1) {
            int md = mindiv[a];
            int acnt=0, dcnt=0;
            while (a%md==0) {
                a/=md;
                ++acnt;
            }
            while (d%md==0) {
                d/=md;
                ++dcnt;
            }
            int dif = acnt - dcnt;
            if (dif > 0) {
                res += dif;
                cur *= pw(md,dif);
            }
        }
        ddiv *= cur;
        if (m+i <= n) v[m+i] = cur;
    }
    cout<<res<<'\n';
    return 0;
}