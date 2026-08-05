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

int A[100100];
vector<int> adj[100100];
int Cnt[100100];
int tCnt[100100];
int res;

void dfs(int cur) {
    res += tCnt[A[cur]];
    vector<int> T;
    for (int i=1; i*i<=A[cur]; i++) {
        if (A[cur]%i) continue;
        T.pb(i);
        if (A[cur] == 1) {
            tCnt[1]++;
            continue;
        }
        if (i*i==A[cur]) {
            res += Cnt[i];
            tCnt[i]++;
        }
        else if (i==1) {
            res += Cnt[1];
            tCnt[1]++; tCnt[A[cur]]++;
        }
        else {
            res += Cnt[i] + Cnt[A[cur]/i];
            tCnt[i]++; tCnt[A[cur]/i]++;
        }
    }
    Cnt[A[cur]]++;
    for (auto &nxt : adj[cur]) {
        dfs(nxt);
    }
    Cnt[A[cur]]--;
    for (auto &i : T) {
        if (A[cur] == 1) {
            tCnt[1]--;
            continue;
        }
        if (i*i==A[cur]) {
            tCnt[i]--;
        }
        else if (i==1) {
            tCnt[1]--; tCnt[A[cur]]--;
        }
        else {
            tCnt[i]--; tCnt[A[cur]/i]--;
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=2; i<=n; i++) {
        int p; cin>>p;
        adj[p].pb(i);
    }
    dfs(1);
    cout<<res<<'\n';
    return 0;
}