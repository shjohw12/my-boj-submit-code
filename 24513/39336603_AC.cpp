// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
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














const int dx[] = { -1,0,0,1 }, dy[] = { 0,-1,1,0 };

// array<array<int, 10>, 10> A;
int A[1010][1010];
int B[1010][1010];





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    memset(B, -1, sizeof(B));


    int n, m; cin >> n >> m;

    using t3 = tuple<int, int, int>;

    vector<t3> que;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> A[i][j];
            if (A[i][j] == 1) {
                que.emplace_back(i, j, 0);
                B[i][j] = 0;
            }
            if (A[i][j] == 2) {
                que.emplace_back(i, j, 0);
                B[i][j] = 0;
            }
        }
    }

    debug(que);

    for (int top = 0; top < sz(que); top++) {
        // debug(A);

        // for (int i = 1; i <= n; i++) {
        //     vector<int> ttt;
        //     for (int j = 1; j <= m; j++) {
        //         ttt.push_back(A[i][j]);
        //     }
        //     debug(ttt);
        // }
        // cerr << endl;


        auto [x, y, lv] = que[top];
        if (A[x][y] == 3) {
            continue;
        }

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 1 && nx <= n && ny >= 1 && ny <= m && A[nx][ny] != -1 && A[nx][ny] != 3) {
                if (A[nx][ny] == 0) {
                    A[nx][ny] = A[x][y];
                    B[nx][ny] = B[x][y] + 1;
                    que.emplace_back(nx, ny, lv + 1);
                }
                else {
                    if (B[nx][ny] == lv + 1 && A[nx][ny] != A[x][y]) {
                        A[nx][ny] = 3;
                    }
                }
            }

        }



    }


    array<int, 3> arr = { 0,0,0 };
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i][j] > 0) {
                arr[A[i][j] - 1]++;
            }
        }
    }




    cout << arr[0] << ' ' << arr[1] << ' ' << arr[2] << '\n';
















    return 0;
}