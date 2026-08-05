#include <bits/stdc++.h>
#define X first
#define Y second
using namespace std;

typedef long long ll;
typedef pair<ll, ll> pt;

vector<pt> p;
pt st;

ll dis(pt a, pt b) {
    return pow(a.X - b.X, 2) + pow(a.Y - b.Y, 2);
}

ll ccw(pt a, pt b, pt c) {
	return (b.X - a.X) * (c.Y - a.Y) - (b.Y - a.Y) * (c.X - a.X);
}

bool cmp(pt a, pt b) {
	ll c = ccw(p[0], a, b);
	return c ? c > 0 : dis(p[0], a) < dis(p[0], b);
}

vector<pt> hull(vector<pt>& p) {
    vector<pt> pv;
    swap(p[0], *min_element(p.begin(), p.end()));
	st = p[0];
	sort(p.begin() + 1, p.end(), cmp);
	for(int i = 0; i < p.size(); i++) {
		while(pv.size() > 1 && ccw(pv[pv.size() - 2], pv.back(), p[i]) <= 0)
			pv.pop_back();
		pv.push_back(p[i]);
	}
    return pv;
}

int inside(vector<pt> &v, pt p) {
	int n = v.size(), st = 1, ed, mi;
	if(ccw(v[0], v[n - 1], p) > 0 || ccw(v[0], v[1], p) < 0)
		return 0;
	ed = n - 1;
	while(st + 1 < ed) {
		mi = (st + ed) / 2;
		ccw(v[0], v[mi], p) > 0 ? st = mi : ed = mi;
	}
	return ccw(v[st], p, v[st + 1]) <= 0;
}

int main() {
    int n, q, r;
    pt cp, tmp;
    vector<vector<pt>> v;
    set<pt> s;
	scanf("%d", &n);
	for(int i = 0; i < n; i++) {
        scanf("%lld %lld", &tmp.X, &tmp.Y);
        s.insert(tmp);
    }
    while(!s.empty()) {
        p.clear();
        for(auto i : s)
            p.push_back(i);
        v.push_back(hull(p));
        for(int i = 0; i < v.back().size(); i++)
            s.erase(v.back()[i]);
    }
    scanf("%d", &q);
    n = v.size();
    while(q--) {
        r = 0;
        scanf("%lld %lld", &tmp.X, &tmp.Y);
        for(int i = 0; i < n; i++) {
            if(!inside(v[i], tmp))
                break;
            r = i + 1;
        }
        printf("%d\n", r);
    }
	return 0;
}