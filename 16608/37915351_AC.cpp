#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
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
    os << ']';
    return os;
}

template<typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p) {
    os << '(' << p.first << ' ' << p.second << ')';
    return os;
}
void debug_out(auto a) {
    cerr << a << endl;
}
void debug_out(auto a, auto b) {
    bool flag = false;
    cerr << '[';
    while (a != b) {
        if (flag) {
            cerr << ' ';
        }
        flag = true;
        cerr << *a++;
    }
    cerr << ']' << endl;
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif


















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n, c, b; cin >> n >> c >> b;

    vector<int> broken(n);

    for (int i = 0; i < b; i++) {
        int a; cin >> a;
        --a;
        broken[a] = 1;
    }

    string res(n, '0');

    for (int i = n - 2; i >= 0; i--) {
        if (broken[i] == 0) {
            if (c >= 2) {
                res[i] = res[i + 1] ^ 1;
                --c;
            }
            else if (c == 1) {
                if (i == 0) {
                    res[i] = res[i + 1] ^ 1;
                    --c;
                }
                else if (res[i + 1] == '1') {
                    res[i] = '0';
                    --c;
                }
                else {
                    res[i] = res[i + 1];
                }
            }
            else {
                res[i] = res[i + 1];
            }
        }
        else {
            if (res[i + 1] == '1') {
                --c;
            }
        }
    }




    cout << res << '\n';

















    return 0;
}