#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct node {
    int x,y,idx;
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    deque<node> v(n);
    for (int i=0; i<n; i++) {
        cin>>v[i].x>>v[i].y;
        --v[i].x, --v[i].y;
        v[i].idx = i;
    }

    sort(all(v), [](node &lhs, node &rhs) {
        return lhs.x < rhs.x;
    });

    deque<node> u;

    using P = pair<int,char>;
    vector<P> res;

    for (int i=0, j=n-1; i<=j;) {
        if (v.front().x != i) {
            assert(v.front().x > i);
            res.insert(res.end(), v.front().x - i, P(v.front().idx + 1, 'U'));
            u.push_back({i, v.front().y, v.front().idx});
            ++i;
            v.pop_front();
        }
        else if (v.back().x != j) {
            assert(j > v.back().x);
            res.insert(res.end(), j - v.back().x, P(v.back().idx + 1, 'D'));
            u.push_back({j, v.back().y, v.back().idx});
            --j;
            v.pop_back();
        }
        else {
            u.push_back(v.front());
            ++i;
            v.pop_front();
        }
    }

    swap(v, u);

    sort(all(v), [](node &lhs, node &rhs) {
        return lhs.y < rhs.y;
    });


    for (int i=0, j=n-1; i<=j;) {
        if (v.front().y != i) {
            assert(v.front().y > i);
            res.insert(res.end(), v.front().y - i, P(v.front().idx + 1, 'L'));
            ++i;
            v.pop_front();
        }
        else if (v.back().y != j) {
            assert(j > v.back().y);
            res.insert(res.end(), j - v.back().y, P(v.back().idx + 1, 'R'));
            --j;
            v.pop_back();
        }
        else {
            ++i;
            v.pop_front();
        }
    }

    cout<<sz(res)<<'\n';
    for (auto [i,j] : res) cout<<i<<' '<<j<<'\n';

    return 0;
}