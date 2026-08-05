#include<bits/stdc++.h>
#define int long long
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

void count_sort(int D, vector<int> &sa, vector<int> &group) {
    int n = sz(sa);
    int lim = max(n, 255LL);
    vector<int> Cnt(lim+1, 0);
    for (int i=0; i<n; i++) {
        ++Cnt[group[min(i+D, n)]];
    }
    for (int i=0; i<lim; i++) {
        Cnt[i+1] += Cnt[i];
    }
    vector<int> tmp(n);
    for (int i=n-1; ~i; i--) {
        tmp[--Cnt[group[min(i+D, n)]]] = i;
    }
    tmp.swap(sa);
}

void getsa(string &s, vector<int> &sa, vector<int> &group) {
    int n = sz(s);
    sa.resize(n);
    for (int i=0; i<n; i++) sa[i] = i;
    group.resize(n+1);
    for (int i=0; i<n; i++) {
        group[i] = s[i];
    }
    vector<int> tmp(n+1);
    group[n] = tmp[n] = 0;
    for (int D=1; D<n; D<<=1) {
        count_sort(D, sa, group);
        count_sort(0, sa, group);
        tmp[sa[0]] = 1;
        for (int i=0; i<n-1; i++) {
            tmp[sa[i+1]] = tmp[sa[i]] +
            (group[sa[i]] != group[sa[i+1]] || group[ sa[i] + D ] != group[ sa[i+1] + D ]);
        }
        tmp.swap(group);
    }
    if (n == 1) group[0] = 1;
    for (auto &i : group) --i;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    string s; cin>>s;
    int n = sz(s);
    vector<int> sa,group,lcp;
    getsa(s,sa,group);
    lcp.resize(n);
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