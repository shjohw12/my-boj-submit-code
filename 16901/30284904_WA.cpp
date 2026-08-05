#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 200200 * 30, C = 2;

// N = 문자열 개수 * 문자열 크기
// C = 문자 개수
// [C]를 없애고 벡터로 동적으로 처리할 수도 있음

struct Trie {
    int chd[N][C];
    // add others if you need
    int size = 1;
    void insert(int n, int idx) {
        int cur = 0;
        for (int i=idx; ~i; i--) {
            int nxt = !!(n & (1<<i));
            if (!chd[cur][nxt]) {
                chd[cur][nxt] = size++;
            }
            cur = chd[cur][nxt];
        }
    }

    int solve(int n, int idx) {
        int cur = 0;
        int ret = 0;
        for (int i=idx; ~i; i--) {
            int nxt = !!(n & (1<<i));
            if (chd[cur][nxt]) {
                cur = chd[cur][nxt];
            }
            else {
                cur = chd[cur][nxt^1];
                ret |= 1<<i;
            }
        }
        return ret;
    }

    void clear() {
        memset(chd, 0, sizeof(int)*size*C);
        size = 1;
    }
} trie;


int getres(vector<int> &v, int idx) {
    if (idx == -1) {
        return sz(v) - 1;
    }
    vector<int> A,B;
    for (auto i : v) {
        if (i & (1<<idx)) A.push_back(i);
        else B.push_back(i);
    }

    if (sz(A) == 0) {
        return getres(B, idx - 1);
    }
    if (sz(B) == 0) {
        return getres(A, idx - 1);
    }
    for (auto i : A) trie.insert(i, idx);

    int ret = inf;

    for (auto i : B) {
        ret = min(ret, trie.solve(i, idx));
    }

    trie.clear();

    return ret + getres(A, idx - 1) + getres(B, idx - 1);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    cout<<getres(v, 29)<<'\n';

    return 0;
}