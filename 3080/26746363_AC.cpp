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
using pp = pair<char,int>;

// struct node {
    // bool valid;
    // int cnt;
    // bool valid;
    // node() : cnt(0), valid(0) {}
// };

int fct[30];
vector<pp> Chd[3030*3030];
vector<bool> trie(3030*3030);
int sz = 1;

void Insert(string &s) {
    int idx = 0;
    for (int i=0; i<sz(s); i++) {
        bool Found = false;
        for (auto &nxt : Chd[idx]) {
            if (s[i] == nxt.x) {
                idx = nxt.y;
                Found = true;
                break;
            }
        }
        if (!Found) {
            Chd[idx].pb(mp(s[i], sz));
            idx = sz++;
        }
    }
    trie[idx] = true;
}

int getres(int idx) {
    int ret = 1;
    int cnt = trie[idx] + sz(Chd[idx]);
    for (auto &nxt : Chd[idx]) {
        ret=1LL*ret*getres(nxt.y)%mod;
    }
    ret=1LL*ret*fct[cnt]%mod;
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    fct[0] = 1;
    for (int i=1; i<30; i++) fct[i]=1LL*fct[i-1]*i%mod;
    while (n--) {
        string s; cin>>s;
        Insert(s);
    }
    cout<<getres(0)<<'\n';
    return 0;
}