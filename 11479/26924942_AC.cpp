#include<bits/stdc++.h>
#define int long long
#define double long double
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


int group[1001001];
int tmp[1001001];
int Cnt[1001001];
int aux[1001001];
int sa[1001001];
int lcp[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    string s; cin>>s;
    int n = sz(s);
    for (int i=0; i<n; i++) {
        sa[i] = i;
        group[i] = s[i];
    }
    group[n] = tmp[n] = 0;
    for (int k=1; k<n; k<<=1) {
        memset(Cnt, 0, sizeof Cnt);
        for (int i=0; i<n; i++) {
            ++Cnt[group[min(i+k, n)]];
        }
        for (int i=1; i<=max(n, 255LL); i++) {
            Cnt[i] += Cnt[i-1];
        }
        for (int i=n-1; ~i; i--) {
            aux[--Cnt[group[min(i+k, n)]]] = i;
        }
        memset(Cnt, 0, sizeof Cnt);
        for (int i=0; i<n; i++) {
            ++Cnt[group[i]];
        }
        for (int i=1; i<=max(n, 255LL); i++) {
            Cnt[i] += Cnt[i-1];
        }
        for (int i=n-1; ~i; i--) {
            sa[--Cnt[group[aux[i]]]] = aux[i];
        }
        tmp[sa[0]] = 1;
        for (int i=1; i<n; i++) {
            tmp[sa[i]] = tmp[sa[i-1]] +
            (group[sa[i-1]] != group[sa[i]] || group[ sa[i-1] + k ] != group[ sa[i] + k ]);
        }
        memcpy(group, tmp, sizeof(int)*(n+1));
    }
    if (n == 1) group[0] = 1;
    for (int i=0; i<n; i++) {
        group[sa[i]] = i;
    }
    // for (int i=0; i<n; i++) --group[i];
    for (int i=0,k=0; i<n; i++, k=k?k-1:0) {
        if (group[i] == n-1) continue;
        for (int j=sa[group[i]+1]; s[i+k]==s[j+k]; k++);
        lcp[group[i]] = k;
    }
    int res = n - sa[0];
    for (int i=1; i<n; i++) {
        res += n - sa[i] - lcp[i-1];
    }
    cout<<res<<'\n';
    return 0;
}