#include<bits/stdc++.h>

using namespace std;

int square(int x) {
    return x * x;
}

vector<int> par;

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

bool Union(int u, int v) {
    u = Find(u);
    v = Find(v);
    if (u != v) {
        par[u] = v;
        return true;
    }
    return false;
}

struct circle {
    int x, y, r;

    circle() {}

    circle(int x, int y, int r) {
        this->x = x;
        this->y = y;
        this->r = r;
    }

    int d2(circle &o) {
        return square(x - o.x) + square(y - o.y);
    }

    bool out(circle &o) {
        return d2(o) > square(r + o.r);
    }

    double solve(circle &o) {
        double ret = sqrt(d2(o) - square(abs(r - o.r)));
        double theta = asin(abs(r - o.r) / sqrt(d2(o)));
        ret += min(r, o.r) * (M_PI / 2. - theta) + max(r, o.r) * (M_PI / 2. + theta);
        return ret * 2;
    }
};

struct edge {
    int u, v;
    double w;

    edge() {}

    edge(int u, int v, double w) {
        this->u = u;
        this->v = v;
        this->w = w;
    }

    bool operator<(const edge &o) const {
        return w < o.w;
    }
};

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);


    int n;
    cin >> n;
    vector<circle> circles(n);
    for (int i = 0; i < n; i++) {
        int x, y, r;
        cin >> x >> y >> r;
        circles[i] = circle(x, y, r);
    }

    vector<edge> edges;
    edges.reserve(n * n);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (circles[i].out(circles[j])) {
                edges.push_back(edge(i, j, circles[i].solve(circles[j])));
            } else {
                edges.push_back(edge(i, j, 0.));
            }
        }
    }

    sort((edges).begin(), (edges).end());

    double res = 0;

    par.resize(n, -1);

    for (auto [u, v, w]: edges) {
        if (Union(u, v)) {
            res += w;
        }
    }

    cout << res << '\n';


    return 0;
}