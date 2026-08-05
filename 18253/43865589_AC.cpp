#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    bool flag = false;
    os << '[';
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif




struct Query {
    int r1, c1, r2, c2, idx;
};


int n, m;
int grid[5][100100];
int res[100100];

int dist[5][100100];

using ai = array<int, 3>;



const int dx[] = { -1,0,0,1 };
const int dy[] = { 0,-1,1,0 };

priority_queue<ai, vector<ai>, greater<ai>> pq;



void dijk(int sx, int sy, int l, int r) {
    for (int i = 0; i < n; i++) {
        for (int j = l; j <= r; j++) {
            dist[i][j] = inf;
        }
    }

    dist[sx][sy] = 0;

    auto valid = [&](int x, int y) {
        return x >= 0 && x < n &&y >= l && y <= r;
    };

    pq.push({ 0, sx,sy });

    while (sz(pq)) {
        auto [d, x, y] = pq.top(); pq.pop();

        if (dist[x][y] != d) {
            continue;
        }

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (valid(nx, ny) && dist[nx][ny] > d + grid[nx][ny]) {
                pq.push({ dist[nx][ny] = d + grid[nx][ny], nx,ny });
            }
        }
    }

}




void solve(int l, int r, vector<Query> &query) {
    if (sz(query) == 0) {
        return;
    }

    int mid = (l + r) / 2;

    vector<Query> L, R;

    for (int i = 0; i < n; i++) {
        dijk(i, mid, l, r);


        for (auto &[r1, c1, r2, c2, idx] : query) {
            res[idx] = min(res[idx], grid[i][mid] + dist[r1][c1] + dist[r2][c2]);
        }
    }


    for (auto &[r1, c1, r2, c2, idx] : query) {
        if (c2 < mid) {
            L.push_back({ r1,c1,r2,c2,idx });
        }
        else if (c1 > mid) {
            R.push_back({ r1,c1,r2,c2,idx });
        }
    }


    if (l != r) {
        solve(l, mid - 1, L);
        solve(mid + 1, r, R);
    }
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }


    int Q; cin >> Q;
    vector<Query> query(Q);

    for (int i = 0; i < Q; i++) {
        int a, b, c, d; cin >> a >> b >> c >> d;
        --a, --b, --c, --d;
        if (b > d) {
            swap(a, c);
            swap(b, d);
        }

        query[i] = { a,b,c,d,i };
    }



    memset(res, 0x3f, sizeof(res));



    solve(0, m - 1, query);


    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }









    return 0;
}