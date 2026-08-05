#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;
    vector<int> A(n);

    for (auto &i : A) cin>>i;

    int sum = accumulate(all(A), 0LL);

    if (sum & 1) {
        cout<<"N"<<'\n';
        return 0;
    }

    int s = 0;
    vector<int> pf;
    for (auto i : A){
        s += i;
        pf.push_back(s);
    }

    s = 0;
    reverse(all(A));
    set<int> sf;
    for (auto i : A) {
        s += i;
        sf.insert(s);
    }

    bool ok = 0;

    for (auto i : pf) {
        s = (sum - i*2) / 2;
        if (sf.count(s) && sf.count(s + i)) {
            ok = 1;
            break;
        }
    }

    cout<<(ok ? "Y" : "N")<<'\n';

    return 0;

}