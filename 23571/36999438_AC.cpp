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














int A[1001001];
int B[1001001];
int L[1001001];
int R[1001001];
int C[1001001];
int pf[1001001];
int sf[1001001];



struct Node1 {
    int val, center, right;
    Node1(int val = 0, int center = 0, int right = 0) : val(val), center(center), right(right) {}
};


struct SEG1 {
    int st, en, le, ri, idx, val, k;
    vector<Node1> A;

    void init(int st, int en) {
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        init(1, st, en);
    }

    void init(int nidx, int st, int en) {
        if (st == en) {
            A[nidx].center = C[st];
            A[nidx].right = R[st];
            A[nidx].val = min(A[nidx].center, A[nidx].right);

            auto [val, center, right] = A[nidx];
            debug(st, en, val, center, right);
            return;
        }
        int mid = (st + en) >> 1;
        init(nidx << 1, st, mid);
        init(nidx << 1 | 1, mid + 1, en);

        Node1 L = A[nidx << 1];
        Node1 R = A[nidx << 1 | 1];

        Node1 ret = Node1();
        ret.right = max(L.right, R.right);
        ret.center = max(L.center, R.center);
        ret.val = min(ret.right, ret.center);
        ret.val = min(ret.val, max(L.center, R.val));
        ret.val = min(ret.val, max(L.val, R.right));

        A[nidx] = ret;
        auto [val, center, right] = A[nidx];
        debug(st, en, val, center, right);

    }

    Node1 solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    Node1 solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return Node1();
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        Node1 L = solve(nidx << 1, st, mid);
        Node1 R = solve(nidx << 1 | 1, mid + 1, en);

        Node1 ret = Node1();
        ret.right = max(L.right, R.right);
        ret.center = max(L.center, R.center);
        ret.val = min(ret.right, ret.center);
        ret.val = min(ret.val, max(L.center, R.val));
        ret.val = min(ret.val, max(L.val, R.right));

        return ret;
    }
};

struct Node2 {
    int val, center, left;
    Node2(int val = 0, int center = 0, int left = 0) : val(val), center(center), left(left) {}
};


struct SEG2 {
    int st, en, le, ri, idx, val, k;
    vector<Node2> A;

    void init(int st, int en) {
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        init(1, st, en);
    }

    void init(int nidx, int st, int en) {
        if (st == en) {
            A[nidx].center = C[st];
            A[nidx].left = L[st];
            A[nidx].val = min(A[nidx].center, A[nidx].left);
            return;
        }
        int mid = (st + en) >> 1;
        init(nidx << 1, st, mid);
        init(nidx << 1 | 1, mid + 1, en);

        Node2 L = A[nidx << 1];
        Node2 R = A[nidx << 1 | 1];

        Node2 ret = Node2();
        ret.left = max(L.left, R.left);
        ret.center = max(L.center, R.center);
        ret.val = min(ret.left, ret.center);
        ret.val = min(ret.val, max(L.left, R.val));
        ret.val = min(ret.val, max(L.val, R.center));

        A[nidx] = ret;
    }

    Node2 solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    Node2 solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return Node2();
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        Node2 L = solve(nidx << 1, st, mid);
        Node2 R = solve(nidx << 1 | 1, mid + 1, en);

        Node2 ret = Node2();
        ret.left = max(L.left, R.left);
        ret.center = max(L.center, R.center);
        ret.val = min(ret.left, ret.center);
        ret.val = min(ret.val, max(L.left, R.val));
        ret.val = min(ret.val, max(L.val, R.center));

        return ret;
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


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> B[i];
    }

    sort(A + 1, A + n + 1);
    sort(B + 1, B + n + 1);


    B[0] = B[n + 1] = inf;

    for (int i = 1; i <= n; i++) {
        L[i] = abs(A[i] - B[i - 1]);
        R[i] = abs(A[i] - B[i + 1]);
        C[i] = abs(A[i] - B[i]);
    }

    for (int i = 1; i <= n; i++) {
        pf[i] = max(pf[i - 1], C[i]);
    }

    for (int i = n; i >= 1; i--) {
        sf[i] = max(sf[i + 1], C[i]);
    }

    pi res = pi(inf, inf);

    // 분할정복세그
    // |||\\\ 꼴(오른쪽에서만 오른쪽 매칭)
    // ///||| 꼴(왼쪽에서만 왼쪽 매칭)

    SEG1 tree1;
    tree1.init(1, n);

    auto [p, q, r] = tree1.solve(1, 2);
    debug(p, q, r);

    SEG2 tree2;
    tree2.init(1, n);

    for (int i = 1; i <= n; i++) {
        int ret = max(pf[i - 1], sf[i + 1]);

        ret = min(ret, max(sf[i + 1], tree1.solve(1, i - 1).val));
        ret = min(ret, max(pf[i - 1], tree2.solve(i + 1, n).val));


        res = min(res, pi(ret, A[i]));
    }



    cout << res.second << '\n';






















    return 0;
}