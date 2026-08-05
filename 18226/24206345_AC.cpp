#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int mod = 1e9+7;

int X[1000100], T[100100];
int fact[100100], inv[100100];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<=n; i++) {
        fact[i] = 1LL*fact[i-1]*i%mod;
        inv[i] = -mod/i*1LL*inv[mod%i]%mod;
    }
    for (int i=2; i<=n; i++) {
        inv[i] = 1LL*inv[i-1]*((inv[i]+mod)%mod)%mod;
    }
    for (int i=1; i<=m; i++) {
        int a; cin>>a>>X[i];
        T[a] = i;
    }
    priority_queue<int, vector<int>, greater<int> > pq;
    int res=1, o=n, x=0;
    for (int i=1; i<=n; i++) {
        if (T[i]) {
            pq.push(T[i]);
            o--;
        }
    }
    for (int i=1; i<=m; i++) {
        X[i] -= x;
        if (o>=X[i] && X[i]>=0) {
            res=1LL*res*fact[o]%mod*inv[o-X[i]]%mod*inv[X[i]]%mod;
            o-=X[i];
            x+=X[i];
        }
        else {
            res=0;
            break;
        }
        while (zmrl(pq) && pq.top()==i) {
            pq.pop();
            o++;
        }
    }
    cout<<res<<'\n';
    return 0;
}