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
ostream &operator<<(ostream &os, pair<auto, auto> v) {
    os << '(' << v.first << ' ' << v.second << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ' ' << get<4>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, vector<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, deque<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, list<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, stack<auto> v) {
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
ostream &operator<<(ostream &os, queue<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.front();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto> v) {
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













struct BIT {
    int node_size, bias;
    vector<int> A;

    void init(int st, int en) {
        node_size = en - st + 1;
        bias = 1 - st;
        A.resize(node_size + 5);
        fill(all(A), 0);
    }

    void init(int st, int en, auto origin) {
        node_size = en - st + 1;
        bias = 1 - st;
        A.resize(node_size + 5);

        for (int i = 1, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }

        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                A[j] += A[i];
            }
        }
    }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx -= idx & -idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] += val;
        }
    }
};






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n, k; cin >> n >> k;
    vector<int> A(n), B(k);

    vector<int> azip(n), bzip(k);

    for (int i = 0; i < sz(A); i++) {
        cin >> A[i];
        azip[i] = A[i];
    }
    for (int i = 0; i < sz(B); i++) {
        cin >> B[i];
        bzip[i] = B[i];
    }

    sort(all(azip));
    azip.erase(unique(all(azip)), azip.end());
    sort(all(bzip));
    bzip.erase(unique(all(bzip)), bzip.end());

    for (auto &i : A) {
        i = lower_bound(all(azip), i) - azip.begin();
    }
    for (auto &i : B) {
        i = lower_bound(all(bzip), i) - bzip.begin();
    }


    A.insert(A.end(), A.begin(), prev(A.end()));

    debug(A, B);

    // B로 실패함수 만들기
    BIT bit;
    bit.init(0, sz(bzip) - 1);

    vector<int> fail(sz(B));
    vector<pi> v(sz(B));

    for (int i = 0; i < sz(B); i++) {
        bit.update(B[i], 1);
        v[i] = pi(bit.solve(B[i] - 1), bit.solve(sz(bzip) - 1) - bit.solve(B[i]));
    }

    debug(v);

    bit.init(0, sz(bzip) - 1);

    auto bmatch = [&](int i, int j)->bool {
        return pi(bit.solve(B[i] - 1), bit.solve(sz(bzip) - 1) - bit.solve(B[i])) == v[j];
    };

    for (int i = 1, j = 0; i < sz(B); i++) {
        while (j && bmatch(i, j) == false) {
            for (int l = i - j; l < i - fail[j - 1]; l++) {
                bit.update(B[l], -1);
            }
            j = fail[j - 1];
        }

        if (bmatch(i, j)) {
            bit.update(B[i], 1);
            fail[i] = ++j;
        }
    }



    debug(fail);

    bit.init(0, sz(azip) - 1);


    auto amatch = [&](int i, int j)->bool {
        return pi(bit.solve(A[i] - 1), bit.solve(sz(azip) - 1) - bit.solve(A[i])) == v[j];
    };


    int res = 0;

    for (int i = 0, j = 0; i < sz(A) && i - j < n; i++) {
        while (j && amatch(i, j) == false) {
            for (int l = i - j; l < i - fail[j - 1]; l++) {
                bit.update(A[l], -1);
            }
            j = fail[j - 1];
        }

        debug(i, j);

        if (amatch(i, j)) {
            if (j == sz(B) - 1) {
                ++res;
                for (int l = i - j; l <= i - fail[j]; l++) {
                    bit.update(A[l], -1);
                }
                j = fail[j];
            }
            else {
                ++j;
            }
            bit.update(A[i], 1);
        }
    }








    cout << res << '\n';

















    return 0;
}