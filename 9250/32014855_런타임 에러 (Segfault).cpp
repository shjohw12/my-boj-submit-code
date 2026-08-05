#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 1010, M = 105, C = 26;

// N = 패턴 개수
// M = 패턴 크기
// C = 문자 개수
// [C]를 없애고 벡터로 동적으로 처리할 수도 있음

struct Trie {
    int chd[N * M + 5][C + 2];
    int fail[N * M + 5]; // 실패링크 = 존재하는 (나 자신이 아닌) 가장 긴 접미사
    int output[N * M + 5]; // 출력링크 = 존재하는 가장 긴 패턴의 끝
    bool end[N * M + 5]; // 이 node가 패턴의 끝인가?
    int end_node[N + 5]; // 패턴의 끝 node
    int cnt[N * M + 5]; // node의 등장 횟수(end node), 등장 인덱스가 필요하다면... 글쎄?
    int size = 1; // node 개수
    int n; // 패턴 개수

    int c2i(char c) {
        return c - 'a';
        // return c - 'A';
    }

    // 패턴 삽입, BFS로 실패링크와 출력링크 만들기
    void init(vector<string> &p) {
        n = sz(p);
        for (int i = 0; i < n; i++) {
            int cur = 0;
            for (auto j : p[i]) {
                int nxt = c2i(j);
                if (!chd[cur][nxt]) {
                    end[size] = 0;
                    chd[cur][nxt] = size++;
                }
                cur = chd[cur][nxt];
            }
            end[cur] = 1;
            end_node[i] = cur;
        }

        queue<int> que;
        for (int i = 0; i < C; i++) {
            // 루트가 가리키는 노드의 실패링크는 루트이다
            if (chd[0][i]) {
                fail[chd[0][i]] = 0;
                que.push(chd[0][i]);
            }
        }
        while (sz(que)) {
            int cur = que.front(); que.pop();
            // 출력링크는 내가 패턴의 끝이라면 나 자신이 되고, 그렇지 않으면 실패링크의 출력링크이다
            if (end[cur]) output[cur] = cur;
            else output[cur] = output[fail[cur]];

            for (int i = 0; i < C; i++) {
                // chd[cur][i] = 나 -> i
                if (chd[cur][i]) {
                    // 나의 실패링크 prv
                    int prv = fail[cur];
                    // 루트 또는 i를 가리키는 노드가 있을 때까지 실패링크를 타고 이동
                    while (prv && !chd[prv][i]) prv = fail[prv];
                    // 그러한 prv를 찾았고 (prv -> i)는 (나 -> i)의 실패링크가 된다
                    fail[chd[cur][i]] = chd[prv][i];
                    que.push(chd[cur][i]);
                }
            }
        }
    }

    void search(string &s) {
        memset(cnt, 0, sizeof(int) * size * C);
        int cur = 0;
        // 문자열 s에서 패턴 검색
        for (auto i : s) {
            int nxt = c2i(i);
            while (cur && !chd[cur][nxt]) cur = fail[cur];
            cur = chd[cur][nxt];
            if (output[cur]) {
                ++cnt[output[cur]];
            }
        }

        // 패턴 등장 횟수 계산 (BFS 역순, 누적하는 방식으로)
        vector<int> order;
        queue<int> que;
        que.push(0);
        while (sz(que)) {
            cur = que.front(); que.pop();
            order.push_back(cur);
            for (int i = 0; i < C; i++) {
                if (chd[cur][i]) {
                    que.push(chd[cur][i]);
                }
            }
        }

        reverse(all(order));

        for (auto i : order) {
            if (end[i] && output[fail[i]]) {
                cnt[output[fail[i]]] += cnt[i];
            }
        }
    }

    bool solve() {
        for (int i = 0; i < n; i++) {
            if (cnt[end_node[i]]) return 1;
        }
        return 0;
    }

    void clear() {
        memset(chd, 0, sizeof(int) * size * C);
        size = 1;
    }
} trie;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    vector<string> A(n);
    for (auto &i : A) cin >> i;

    trie.init(A);

    int Q; cin >> Q;
    while (Q--) {
        string s; cin >> s;
        trie.search(s);
        cout << (trie.solve() ? "YES" : "NO") << '\n';
    }


    return 0;
}