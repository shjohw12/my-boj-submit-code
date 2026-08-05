#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream &operator<<(ostream &os, priority_queue<T1, T2, T3> v) {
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

    map<char, int> mp;
    mp['B'] = 1;
    mp['S'] = 2;
    mp['G'] = 3;
    mp['P'] = 4;
    mp['D'] = 5;

    vector<string> arr(n);
    vector<int> level(n);
    for (int i = 0; i < n; i++) {
        string t; cin >> t;
        arr[i] = t;
        reverse(all(t));
        t.pop_back();
        reverse(all(t));
        level[i] = stoll(t);
    }

    vector<string> res;

    pair<int, int> idx = pair(inf, inf);

    for (int i = 0; i < n; i++) {
        char itier = arr[i][0];
        int ilevel = level[i];
        for (int j = i + 1; j < n; j++) {
            char jtier = arr[j][0];
            int jlevel = level[j];
            if (mp[itier] > mp[jtier] || (mp[itier] == mp[jtier] && ilevel < jlevel)) {
                idx = min(idx, pair(i, -j));
            }
        }
    }

    if (idx.first == inf) {
        cout << "OK" << '\n';
    }
    else {
        int i = idx.first;
        int j = -idx.second;

        res.push_back(arr[j]);
        res.push_back(arr[i]);

        cout << "KO" << '\n';
        for (auto x : res) {
            cout << x << ' ';
        }

        cout << '\n';
    }




















    return 0;
}