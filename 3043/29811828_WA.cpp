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
        if (v.front().x == i) {
            u.push_back(v.front());
            ++i;
            v.pop_front();
            continue;
        }

        if (v.back().x == j) {
            u.push_back(v.back());
            --j;
            v.pop_back();
            continue;
        }

        if (v.front().x > i) {
            res.insert(res.end(), v.front().x - i, P(v.front().idx + 1, 'U'));
            u.push_back(v.front());
            ++i;
            v.pop_front();
        }
        else if (v.back().x < j) {
            res.insert(res.end(), j - v.back().x, P(v.back().idx + 1, 'D'));
            u.push_back(v.back());
            --j;
            v.pop_back();
        }
        else if (v.front().x < i) {
            res.insert(res.end(), i - v.front().x, P(v.front().idx + 1, 'D'));
            u.push_back(v.front());
            ++i;
            v.pop_front();
        }
        else if (v.back().x > j) {
            res.insert(res.end(), v.back().x - j, P(v.back().idx + 1, 'U'));
            u.push_back(v.back());
            --j;
            v.pop_back();
        }
        else {
            assert(0);
        }
    }

    swap(v, u);

    sort(all(v), [](node &lhs, node &rhs) {
        return lhs.y < rhs.y;
    });

    for (int i=0, j=n-1; i<=j;) {
        if (v.front().y == i) {
            ++i;
            v.pop_front();
            continue;
        }
        if (v.back().y == j) {
            --j;
            v.pop_back();
            continue;
        }

        if (v.front().y > i) {
            res.insert(res.end(), v.front().y - i, P(v.front().idx + 1, 'L'));
            ++i;
            v.pop_front();
        }
        else if (v.back().y < j) {
            res.insert(res.end(), j - v.back().y, P(v.back().idx + 1, 'R'));
            --j;
            v.pop_back();
        }
        else if (v.front().y < i) {
            res.insert(res.end(), i - v.front().y, P(v.front().idx + 1, 'R'));
            u.push_back(v.front());
            ++i;
            v.pop_front();
        }
        else if (v.back().y > j) {
            res.insert(res.end(), v.back().y - j, P(v.back().idx + 1, 'L'));
            u.push_back(v.back());
            --j;
            v.pop_back();
        }
        else {
            assert(0);
        }
    }

    cout<<sz(res)<<'\n';
    for (auto [i,j] : res) cout<<i<<' '<<j<<'\n';

    return 0;
}