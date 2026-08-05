#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
ostream& operator<<(ostream& os, C container) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    int n; cin >> n;
    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
    }

    using P = pair<int, int>;
    vector<P> lr(n);
    for (auto& x : lr) {
        cin >> x.first >> x.second;
        --x.first, --x.second;
    }


    vector<P> node(4 * n);
    // node[i] = 구간 트리의 노드 i의 범위

    int mx = 0;

    function<void(int, int, int)> init = [&](int nidx, int st, int en)->void {
        mx = max(mx, nidx);
        node[nidx] = pair(st, en);

        if (st != en) {
            int mid = (st + en) >> 1;

            init(nidx << 1, st, mid);
            init(nidx << 1 | 1, mid + 1, en);
        }
    };


    // 구간 트리는 1부터 mx까지의 번호를 가짐
    // 원본 노드는 mx + 1 부터 mx + n 까지 가지도록

    vector<int> node_val(mx + n + 1);
    for (int i = 0, j = mx + 1; i < n; i++, j++) {
        node_val[j] = arr[i];
    }

    init(1, 0, n - 1);

    debug(mx);

    int org_idx;

    vector<vector<int>> adj(mx + n + 1);
    vector<vector<int>> rev(mx + n + 1);

    function<void(int, int, int)> addedge = [&](int nidx, int st, int en)-> void {

        adj[mx + 1 + org_idx].push_back(nidx);
        rev[nidx].push_back(mx + 1 + org_idx);

        if (st != en) {
            int mid = (st + en) >> 1;
            if (org_idx <= mid) {
                addedge(nidx << 1, st, mid);
            }
            else {
                addedge(nidx << 1 | 1, mid + 1, en);
            }
        }
    };


    for (int i = 0; i < n; i++) {
        org_idx = i;
        addedge(1, 0, n - 1);
    }

    int le, ri;

    function<void(int, int, int)> addedge2 = [&](int nidx, int st, int en)->void {
        if (st > ri || en < le || le > ri) {
            return;
        }



        if (le <= st && en <= ri) {
            adj[nidx].push_back(mx + 1 + org_idx);
            rev[mx + 1 + org_idx].push_back(nidx);
            return;
        }

        int mid = (st + en) >> 1;
        addedge2(nidx << 1, st, mid);
        addedge2(nidx << 1 | 1, mid + 1, en);
    };

    for (int i = 0; i < n; i++) {
        org_idx = i;
        tie(le, ri) = lr[i];
        addedge2(1, 0, n - 1);
    }

    debug(adj);

    vector<char> vis(mx + n + 1);
    vector<int> post;

    function<void(int)> getpost = [&](int cur) {
        vis[cur] = true;
        for (auto nxt : rev[cur]) {
            if (vis[nxt] == false) {
                getpost(nxt);
            }
        }
        post.push_back(cur);
    };

    for (int i = 1; i <= mx + n; i++) {
        if (vis[i] == false) {
            getpost(i);
        }
    }

    vector<vector<int>> scc(mx + n + 1);
    vector<int> sccinv(mx + n + 1);

    int sccnum = 0;

    function<void(int)> getscc = [&](int cur) {
        scc[sccnum].push_back(cur);
        sccinv[cur] = sccnum;

        vis[cur] = false;
        for (auto nxt : adj[cur]) {
            if (vis[nxt] == true) {
                getscc(nxt);
            }
        }
    };

    reverse(all(post));

    for (auto x : post) {
        if (vis[x] == true) {
            ++sccnum;
            getscc(x);
        }
    }

    vector<int> dp(sccnum + 1);
    vector<int> indeg(sccnum + 1);

    for (int i = 1; i <= mx + n; i++) {
        for (auto nxt : adj[i]) {
            if (sccinv[i] != sccinv[nxt]) {
                int nxtscc = sccinv[nxt];
                ++indeg[nxtscc];
            }
        }
    }

    // for (int i = 0; i < n; i++) {
    //     int sccidx = sccinv[mx + 1 + i];
    //     dp[sccidx] = max(dp[sccidx], arr[i]);
    // }


    vector<int> que;

    debug(scc);

    for (int i = 1; i <= sccnum; i++) {
        if (indeg[i] == 0) {
            que.push_back(i);

            for (auto vtx : scc[i]) {
                if (vtx >= mx + 1) {
                    dp[i] = max(dp[i], arr[vtx - (mx + 1)]);
                }
            }

        }
    }

    debug(que);

    for (int top = 0; top < sz(que); top++) {
        int curscc = que[top];

        for (auto cur : scc[curscc]) {
            for (auto nxt : adj[cur]) {
                int nxtscc = sccinv[nxt];

                if (curscc != nxtscc) {
                    --indeg[nxtscc];
                    dp[nxtscc] = max(dp[nxtscc], dp[curscc]);


                    if (indeg[nxtscc] == 0) {
                        que.push_back(nxtscc);

                        if (sz(scc[nxtscc]) >= 2) {

                            for (auto vtx : scc[nxtscc]) {
                                if (vtx >= mx + 1) {
                                    dp[nxtscc] = max(dp[nxtscc], arr[vtx - (mx + 1)]);
                                }
                            }

                        }
                    }
                }
            }
        }
    }




    for (int i = 0; i < n; i++) {
        int sccidx = sccinv[mx + 1 + i];
        cout << dp[sccidx] << ' ';
    }


    cout << '\n';


























    return 0;
}