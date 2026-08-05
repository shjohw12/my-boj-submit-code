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
const int mod = 1e9+7;

// struct node {
    // bool valid;
    // int cnt;
    // bool valid;
    // node() : cnt(0), valid(0) {}
// };

int fct[3030];
int Chd[26][4004004];
vector<bool> trie(4004004);
int sz = 1;

void Insert(string &s) {
    int idx = 0;
    for (int i=0; i<sz(s); i++) {
        int cur = s[i]-'A';
        if (!Chd[cur][idx]) {
            Chd[cur][idx] = sz++;
            assert(sz < 4004004);
        }
        idx = Chd[cur][idx];
    }
    trie[idx] = true;
}

int getres(int idx) {
    int ret = 1;
    int cnt = trie[idx];
    for (int i=0; i<26; i++) {
        if (Chd[i][idx]) {
            ++cnt;
            ret=ret*getres(Chd[i][idx])%mod;
        }
    }
    ret=ret*fct[cnt]%mod;
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    fct[0] = 1;
    for (int i=1; i<=n; i++) fct[i]=fct[i-1]*i%mod;
    while (n--) {
        string s; cin>>s;
        Insert(s);
    }
    cout<<getres(0)<<'\n';
    return 0;
}