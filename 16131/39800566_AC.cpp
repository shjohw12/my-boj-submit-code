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
















int room[105];
int sang[105];
int bul[105];




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, A, B, m; cin >> n >> A >> B >> m;


    iota(room, room + 105, 0);


    int res1 = 0;
    int ss = 0;
    int res2 = 0;

    for (int x = 1; x <= m; x++) {


        int where1 = -1, whereA = -1;

        for (int i = 1; i <= n; i++) {
            if (room[i] == 1) {
                where1 = i;
            }
            if (room[i] == A) {
                whereA = i;
            }
        }

        if (abs(where1 - whereA) <= B) {
            ++res1;
            ++ss;
            res2 = max(res2, ss);
        }
        else {
            ss = 0;
        }



        if (x == m) {
            break;
        }


        for (int i = 1; i <= n; i++) {
            cin >> sang[i];
        }

        for (int i = 1; i <= n; i++) {
            cin >> bul[i];
        }

        for (int i = 1; i < n; i++) {
            int j = i + 1;

            int &L = room[i];
            int &R = room[j];

            int Lscore = sang[L] - bul[L];
            int Rscore = sang[R] - bul[R];

            if (Lscore >= 0 && Rscore >= 0) {
                if (Rscore >= Lscore + 2) {
                    sang[L] += 2;
                    sang[R] -= 2;
                    swap(L, R);
                    continue;
                }
            }
            if (Lscore >= 0 && Rscore < 0) {
                continue;
            }
            if (Rscore >= 0 && Lscore < 0) {
                sang[L] += 2;
                sang[R] -= 2;
                swap(L, R);
                continue;
            }
            if (Lscore < 0 && Rscore < 0) {
                if (Rscore >= Lscore + 4) {
                    sang[L] += 2;
                    sang[R] -= 2;
                    swap(L, R);
                    continue;
                }
            }
        }




    }






    cout << res1 << ' ' << res2 << '\n';














    return 0;
}