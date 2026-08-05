#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> Idx[26][20];
int SZ[26];
int last[26];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<string> v(n);
    for (auto &i : v) cin>>i;

    for (int i=0; i<n; i++) {
        for (int j=sz(v[i])-1; ~j; j--) {
            Idx[v[i][j] - 'A'][i].push_back(j);
            SZ[v[i][j] - 'A']++;
        }
    }

    memset(last, -1, sizeof(last));

    using P = pair<string,int>;

    string res;

    for (int tt=0; tt<26; tt++) {

        while (SZ[tt]) {
            vector<P> u;
            for (int i=0; i<n; i++) {
                if (sz(Idx[tt][i])) {
                    int x = Idx[tt][i].back();
                    u.push_back(P(v[i].substr(last[i]+1, x-last[i]), i));
                }
            }
            P mn = *min_element(all(u));
            res += mn.first;
            int idx = mn.second;
            int lim = Idx[tt][idx].back();
            for (int i=last[idx]+1; i<=lim; i++) {
                int c = v[idx][i] - 'A';
                --SZ[c];
                assert(sz(Idx[c][idx]));
                Idx[c][idx].pop_back();
            }
            last[idx] = lim;
        }
    }

    cout<<res<<'\n';

    return 0;
}