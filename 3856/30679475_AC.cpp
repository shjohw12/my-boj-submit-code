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


    while (1) {
        int n; cin>>n;
        if (n == 0) break;


        int a1 = 0, a2 = 0;
        while (n--) {
            string t; int x; cin>>t>>x;
            if (t == "DROP") {
                cout<<"DROP 2 "<<x<<'\n';
                a2 += x;
            }
            else {
                if (x > a1) {
                    if (a1 > 0) {
                        cout<<"TAKE 1 "<<a1<<'\n';
                        x -= a1;
                    }
                    cout<<"MOVE 2->1 "<<a2<<'\n';
                    a1 = a2;
                    a2 = 0;
                }
                cout<<"TAKE 1 "<<x<<'\n';
                a1 -= x;
            }
        }

        cout<<'\n';
    }


    return 0;
}