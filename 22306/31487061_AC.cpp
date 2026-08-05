#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Segtree {
    struct Node {
        int val, lazy;
        Node(int val = 0, int lazy = 0) : val(val), lazy(lazy) {}
    };

    vector<Node> A;

    Segtree(int node_size) : A((node_size + 5) << 2) {}

    // Segtree(int st, int en, auto origin) : A((en - st + 5) << 2) {
    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx].val = origin[st];
    //         return;
    //     }
    //     init(nidx << 1, st, (st + en) >> 1, origin);
    //     init(nidx << 1 | 1, ((st + en) >> 1) + 1, en, origin);

    //     A[nidx].val = A[nidx << 1].val + A[nidx << 1 | 1].val;

    //     // A[nidx].val = min(A[nidx << 1].val, A[nidx << 1 | 1].val);

    //     // A[nidx].val = max(A[nidx << 1].val, A[nidx << 1 | 1].val);
    // }

    void clear() {
        fill(all(A), Node());
    }

    void prop(int nidx, int st, int en) {
        if (!A[nidx].lazy) return;
        A[nidx].val += (en - st + 1) * A[nidx].lazy;

        // A[nidx].val = A[nidx].lazy;

        if (st != en) {
            A[nidx << 1].lazy += A[nidx].lazy;
            A[nidx << 1 | 1].lazy += A[nidx].lazy;
        }
        A[nidx].lazy = 0;
    }

    int sumq(int nidx, int st, int en, int le, int ri) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) return 0;
        if (le <= st && en <= ri) return A[nidx].val;
        return sumq(nidx << 1, st, (st + en) >> 1, le, ri) + sumq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri);
    }

    // int minq(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) return inf;
    //     if (le <= st && en <= ri) return A[nidx].val;
    //     return min(minq(nidx << 1, st, (st + en) >> 1, le, ri),
    //         minq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    // }

    // int maxq(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) return minf;
    //     if (le <= st && en <= ri) return A[nidx].val;
    //     return max(maxq(nidx << 1, st, (st + en) >> 1, le, ri),
    //         maxq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    // }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) return;
        if (le <= st && en <= ri) {
            A[nidx].val += (en - st + 1) * val;

            // A[nidx].val = val;

            if (st != en) {
                A[nidx << 1].lazy += val;
                A[nidx << 1 | 1].lazy += val;
            }
            return;
        }
        update(nidx << 1, st, (st + en) >> 1, le, ri, val);
        update(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri, val);
        A[nidx].val = A[nidx << 1].val + A[nidx << 1 | 1].val;
    }

    // find idx with k-th element
    // int find_kth(int nidx, int st, int en, int k) {
    //     prop(nidx, st, en);
    //     if (k <= 0 || A[nidx].val < k) return -1;
    //     if (st == en) return st;
    //     prop(nidx << 1, st, (st + en) >> 1);
    //     if (A[nidx << 1].val >= k) return find_kth(nidx << 1, st, (st + en) >> 1, k);
    //     return find_kth(nidx << 1 | 1, ((st + en) >> 1) + 1, en, k - A[nidx << 1].val);
    // }
};

const int N = 100100;

vector<int> adj[N];
int par[N];
int sub[N];
int lv[N];


// 한 체인은 in에서 연속으로 존재 -> segtree
// top[x] : x를 포함하는 체인의 꼭대기 정점
// dep[x] : 체인 x의 깊이
int in[N], inv[N], top[N], dep[N];
int num;

// x를 루트로 하는 서브트리
// in[x] ~ in[x] + sub[x] - 1

// x를 포함하는 체인의 꼭대기 정점부터 x까지
// in[top[x]] ~ in[x]

map<int, int> ma[N];
// 처음에는 모두 0번
int group[N];
int group_num = 0;
int C[N];


void getsub(int cur) {
    sub[cur] = 1;

    for (int i = 0; i < sz(adj[cur]); i++) {
        lv[adj[cur][i]] = lv[cur] + 1;
        getsub(adj[cur][i]);
        sub[cur] += sub[adj[cur][i]];
        if (sub[adj[cur][i]] > sub[adj[cur][0]]) swap(adj[cur][i], adj[cur][0]);
    }
}

// top[1] = 1;
void hld(int cur) {
    in[cur] = ++num;
    inv[num] = cur;

    for (auto nxt : adj[cur]) {
        top[nxt] = nxt == adj[cur][0] ? top[cur] : nxt;
        dep[nxt] = dep[cur] + (nxt != adj[cur][0]);
        hld(nxt);
    }
}

void make_group(int cur, int prv_num, int a) {
    if (--ma[prv_num][C[cur]] == 0) ma[prv_num].erase(C[cur]);
    ++ma[group_num][C[cur]];
    group[cur] = group_num;

    for (auto nxt : adj[cur]) {
        if (group[nxt] != prv_num || nxt == a) continue;
        make_group(nxt, prv_num, a);
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, Q; cin >> n >> Q;

    for (int i = 2; i <= n; i++) {
        cin >> par[i];
        adj[par[i]].push_back(i);
    }

    for (int i = 1; i <= n; i++) {
        cin >> C[i];
        ++ma[0][C[i]];
    }

    getsub(1);
    top[1] = 1;
    hld(1);

    Segtree subcnt(n);

    for (int i = 1; i <= n; i++) {
        subcnt.update(1, 1, n, in[i], in[i], sub[i]);
    }

    Q += n - 1;

    int lst = 0;

    while (Q--) {
        int t, a; cin >> t >> a;
        a ^= lst;

        // a의 부모와 a의 간선을 끊는다
        if (t == 1) {
            // 현재 컴포넌트의 root 찾기
            // hld + 이분탐색

            int cur = par[a];
            int root = -1;
            for (int tt = 1;; tt++) {
                // assert(tt < 1000000);
                int ttop = top[cur];
                if (group[ttop] != group[a]) break;
                else {
                    if (ttop == 1) {
                        cur = root = 1;
                        break;
                    }
                    root = ttop;
                    cur = par[ttop];
                }
            }

            if (cur != 1) {
                for (int le = in[top[cur]], ri = in[cur]; le <= ri;) {
                    int mid = (le + ri) / 2;

                    int iinv = inv[mid];

                    if (group[iinv] == group[a]) {
                        root = iinv;
                        ri = mid - 1;
                    }
                    else {
                        le = mid + 1;
                    }
                }
                assert(~root);
            }

            assert(group[root] == group[a]);

            int cc = subcnt.sumq(1, 1, n, in[root], in[root]);
            int my = subcnt.sumq(1, 1, n, in[a], in[a]);

            // par[my] ~ root의 subcnt를 my만큼 빼주는 작업
            cur = par[a];

            // if (a == 3) cout << cur << ' ' << root << endl;

            for (int tt = 1;; tt++) {
                // assert(tt < 1000000);
                if (top[cur] != top[root]) {
                    subcnt.update(1, 1, n, in[top[cur]], in[cur], -my);
                    cur = par[top[cur]];
                }
                else {
                    subcnt.update(1, 1, n, in[root], in[cur], -my);
                    break;
                }
            }

            ++group_num;
            // a의 서브트리가 새로운 그룹이 된다
            if (cc > 2 * my) {
                make_group(a, group[a], a);
            }
            // 나머지가 새로운 그룹이 된다
            else {
                make_group(root, group[a], a);
            }
        }
        else {
            lst = sz(ma[group[a]]);
            cout << lst << '\n';
        }
    }


    return 0;
}