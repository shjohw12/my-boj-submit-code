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

void countsort(int k, vector<int> &sa, vector<int> &group) {
    int n = sz(sa);
    int lim = max(n, 255LL);
    vector<int> Cnt(lim+1, 0);
    for (int i=0; i<n; i++) {
        ++Cnt[group[min(i+k, n)]];
    }
    for (int i=1; i<=lim; i++) {
        Cnt[i] += Cnt[i-1];
    }
    vector<int> tmp(n);
    for (int i=n-1; ~i; i--) {
        tmp[--Cnt[group[ min(sa[i]+k, n) ]]] = sa[i];
    }
    // tmp.swap(sa);
    swap(tmp, sa);
}

void getlcp(string &s, vector<int> &sa, vector<int> &group, vector<int> &lcp) {
    int n = sz(s);
    sa.resize(n);
    group.resize(n+1);
    lcp.resize(n);
    for (int i=0; i<n; i++) {
        sa[i] = i;
        group[i] = s[i];
    }
    vector<int> tmp(n+1);
    group[n] = tmp[n] = 0;
    for (int k=1; k<n; k<<=1) {
        countsort(k, sa, group);
        countsort(0, sa, group);
        tmp[sa[0]] = 1;
        for (int i=1; i<n; i++) {
            tmp[sa[i]] = tmp[sa[i-1]] +
            (group[sa[i-1]] != group[sa[i]] || group[ sa[i-1] + k ] != group[ sa[i] + k ]);
        }
        // tmp.swap(group);
        swap(tmp, group);
    }
    if (n == 1) group[0] = 1;
    for (auto &i : group) --i;

    for (int i=0,k=0; i<n; i++, k=k?k-1:0) {
        if (group[i] == n-1) continue;
        for (int j=sa[group[i]+1]; s[i+k]==s[j+k]; k++);
        lcp[group[i]] = k;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    string s; cin>>s;
    int n = sz(s);
    vector<int> sa,group,lcp;
    getlcp(s,sa,group,lcp);
    int res = n - sa[0];
    for (int i=1; i<n; i++) {
        res += n - sa[i] - lcp[i-1];
    }
    cout<<res<<'\n';
    return 0;
}