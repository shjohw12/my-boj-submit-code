#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int N = 1e5;

int A[100100];
int mindiv[100100];
vector<int> adj[100100];
int Cnt[100100];
int tCnt[100100];
int res;

void dfs(int cur) {
    vector<int> T;
    int tmp = A[cur];
    res += tCnt[A[cur]];
    if (A[cur] != 1) res += Cnt[1];
    tCnt[1]++;
    for (int i=2; i*i<=tmp; i++) {
        if (tmp%i) continue;
        while (tmp%i == 0) tmp/=i;
        if (i != A[cur]/i) res += Cnt[i] + Cnt[A[cur]/i];
        else res += Cnt[i];
        T.pb(i);
        tCnt[i]++;
    }
    if (tmp > 1) {
        if (tmp != A[cur]/tmp) res += Cnt[tmp] + Cnt[A[cur]/tmp];
        else res += Cnt[tmp];
        T.pb(tmp);
        tCnt[tmp]++;
    }
    Cnt[A[cur]]++;
    for (auto &nxt : adj[cur]) {
        dfs(nxt);
    }
    Cnt[A[cur]]--;
    tCnt[1]--;
    for (auto &t : T) {
        tCnt[t]--;
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=2; i<=n; i++) {
        int p; cin>>p;
        adj[p].pb(i);
    }
    dfs(1);
    cout<<res<<'\n';
    return 0;
}