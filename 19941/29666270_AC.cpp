#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    string s; cin>>s;

    deque<int> people,ham;

    int res = 0;

    for (int i=0; i<n; i++) {
        if (s[i] == 'P') {
            if (sz(ham)) {
                while (sz(ham) && i - ham.front() > k) ham.pop_front();
                if (sz(ham) && i - ham.front() <= k) {
                    ++res;
                    ham.pop_front();
                }
                else {
                    people.push_back(i);
                }
            }
            else {
                people.push_back(i);
            }
        }
        else {
            if (sz(people)) {
                while (sz(people) && i - people.front() > k) people.pop_front();
                if (sz(people) && i - people.front() <= k) {
                    ++res;
                    people.pop_front();
                }
                else {
                    ham.push_back(i);
                }
            }
            else {
                ham.push_back(i);
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}