#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
const int nsize = 1e5+1;

struct query {
    int type, seq, left, right, k;
};

int n;
vector <query> qv;
int tree[nsize*2];
int res[nsize];

int solve(int left, int right) {
    int ret = 0;
    for (left += n, right += n; left <= right; left /= 2, right /= 2) {
        if (left & 1) {
            ret += tree[left++];
        }
        if (!(right & 1)) {
            ret += tree[right--];
        }
    }
    return ret;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int t;
        scanf(" %d", &t);
        qv.pb({1, i, 0, 0, t});
    }
    int m;
    scanf(" %d", &m);
    for (int i = 0; i < m; i++) {
        int a, b, k;
        scanf(" %d %d %d", &a, &b, &k);
        qv.pb({2, i, a, b, k});
    }
    sort(qv.begin(), qv.end(), [&](query q1, query q2) {
        if (q1.k != q2.k) {
            return q1.k > q2.k;
        }
        return q1.type > q2.type;
    });
    for (query q : qv) {
        if (q.type < 2) {
            for (int i = q.seq + n; i > 0; i /= 2) tree[i] += 1;
        }
        else {
            res[q.seq] = solve(q.left-1, q.right-1);
        }
    }
    for (int i = 0; i < m; i++) printf("%d\n", res[i]);
    return 0;
}