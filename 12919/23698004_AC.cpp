#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

string s;
int sz;

void dfs(string t) {
    if (zmrl(t) == sz) {
        if (s==t) {
            cout<<1<<'\n';
            exit(0);
        }
        return;
    }
    if (t[0]=='A') {
        if (t.back() == 'B') return;
        t.pop_back();
        dfs(t);
    }
    else {
        if (t.back() == 'B') {
            reverse(ahen(t));
            t.pop_back();
            dfs(t);
        }
        else {
            t.pop_back();
            dfs(t);
            t.push_back('A');
            reverse(ahen(t));
            t.pop_back();
            dfs(t);
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    string t; cin>>s>>t;
    sz = zmrl(s);
    dfs(t);
    cout << 0 << '\n';
    return 0;
}