#include<bits/stdc++.h>

using namespace std;


template<typename T, typename U>
struct Seg {
    int st, en, le, ri;
    T id;
    U lazy_id, val;
    vector<T> node;
    vector<U> lazy, lazy2;

    T merge(T L, T R) {
        return min(L, R);
    }

    void to_lazy(int nidx, int st, int en, U val) {
        lazy[2 * nidx] = min(lazy[2 * nidx], val);
        lazy[2 * nidx + 1] = min(lazy[2 * nidx + 1], val);

        lazy2[2 * nidx] = lazy2[nidx];
        lazy2[2 * nidx + 1] = lazy2[nidx];
    }

    void to_node(int nidx, int st, int en, U val, int _2) {
        if (_2) {
            node[nidx] = (int) 1e9;
        }
        node[nidx] = min(node[nidx], val);
    }

    void init(int st, int en, T id, U lazy_id) {
        this->st = st, this->en = en;
        this->id = id;
        this->lazy_id = lazy_id;
        int n = en - st + 1;
        n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
        node.resize(n);
        fill((node).begin(), (node).end(), id);
        lazy.resize(n);
        fill((lazy).begin(), (lazy).end(), lazy_id);
        lazy2.resize(n);
    }

    void init(int st, int en, auto origin, T id, U lazy_id) {
        this->st = st, this->en = en;
        this->id = id;
        this->lazy_id = lazy_id;
        int n = en - st + 1;
        n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
        node.resize(n);
        _init(1, st, en, origin);
        lazy.resize(n);
        fill((lazy).begin(), (lazy).end(), lazy_id);
    }

    void _init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            node[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;
        _init(2 * nidx, st, mid, origin);
        _init(2 * nidx + 1, mid + 1, en, origin);
        node[nidx] = merge(node[2 * nidx], node[2 * nidx + 1]);
    }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == lazy_id && lazy2[nidx] == 0) {
            return;
        }
        to_node(nidx, st, en, lazy[nidx], lazy2[nidx]);
        if (st != en) {
            to_lazy(nidx, st, en, lazy[nidx]);
        }
        lazy[nidx] = lazy_id;
        lazy2[nidx] = 0;
    }

    T solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    T solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return id;
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) / 2;
        return merge(solve(2 * nidx, st, mid), solve(2 * nidx + 1, mid + 1, en));
    }

    void update(int le, int ri, U val) {
        this->le = le, this->ri = ri;
        this->val = val;
        _update(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            to_node(nidx, st, en, val, 0);
            if (st != en) {
                to_lazy(nidx, st, en, val);
            }
            return;
        }
        int mid = (st + en) / 2;
        _update(2 * nidx, st, mid);
        _update(2 * nidx + 1, mid + 1, en);
        node[nidx] = merge(node[2 * nidx], node[2 * nidx + 1]);
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K;
    cin >> n >> K;

    vector<int> co(2 * n);

    struct pan {
        int l, r, k;

        bool operator<(const pan &o) const {
            return k != o.k ? k < o.k : r < o.r;
        }
    };

    vector<pan> Pan(n);

    for (int i = 0; i < n; i++) {
        auto &x = Pan[i];
        cin >> x.l >> x.r >> x.k;
        co[2 * i] = x.l;
        co[2 * i + 1] = x.r;
    }

    sort((co).begin(), (co).end());
    co.erase(unique((co).begin(), (co).end()), co.end());

    auto get = [&co](int x) -> int {
        return lower_bound((co).begin(), (co).end(), x) - co.begin();
    };

    sort((Pan).begin(), (Pan).end());

    Seg<int, int> dp;
    dp.init(0, (int) (co).size() - 1, (int) 1e9, (int) 1e9);

    auto dp_nxt = dp;

    for (int i = 0; i < (int) (Pan).size(); i++) {
        auto &pan = Pan[i];
        int l = pan.l;
        int r = pan.r;
        l = get(l);
        r = get(r);

        if (pan.k == 1) {
            dp.update(l, r, 0);
        } else {
            dp_nxt.update(l, r, dp.solve(l, r) + 1);

            if (i < (int) (Pan).size() - 1 && Pan[i].k != Pan[i + 1].k) {
                swap(dp, dp_nxt);
                dp.lazy2[1] = 0;
                dp_nxt.lazy2[1] = 1;
            }
            if (i == (int) (Pan).size() - 1) {
                swap(dp, dp_nxt);
                dp.lazy2[1] = 0;
            }
        }
    }

    int res = dp.solve(0, (int) (co).size() - 1);
    if (res > 1e7) {
        res = -1;
    }

    cout << res << '\n';


    return 0;
}