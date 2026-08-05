#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



// N = 패턴 개수 * 패턴 크기
// C = 문자 개수

const int N = 25 * 20;
const int C = 3;

struct Trie {
    int chd[N + 5][C];
    string what[N + 5];
    int fail[N + 5]; // 실패링크 = (나 자신이 아닌) 가장 긴 접미사
    int output[N + 5]; // 출력링크 = 접미사 중에 가장 긴 패턴의 끝
    int inv[N + 5]; // node가 몇번째 패턴의 끝? (없다면 -1)
    int match[N + 5];
    int size = 1; // node 개수
    int n; // 패턴 개수

    int c2i(char c) {
        // return c - 'a';
        return c - 'A';
    }

    // 패턴 삽입, bfs로 실패링크와 출력링크 만들기
    void init(vector<string> &pat) {
        n = sz(pat);
        for (int i = 0; i < n; i++) {
            int cur = 0;
            for (auto j : pat[i]) {
                int nxt = c2i(j);
                if (chd[cur][nxt] == 0) {
                    inv[size] = -1;
                    match[size] = 0;
                    chd[cur][nxt] = size++;
                }
                what[chd[cur][nxt]] = what[cur] + string(1, j);
                cur = chd[cur][nxt];
            }
            inv[cur] = i;
            match[cur] = 1;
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

            // cout << cur << ' ' << what[cur] << endl;

            match[cur] += match[fail[cur]];

            // 출력링크는 내가 패턴의 끝이라면 나 자신이 되고, 그렇지 않으면 실패링크의 출력링크이다
            if (inv[cur] != -1) {
                output[cur] = cur;
            }
            else {
                output[cur] = output[fail[cur]];
            }

            for (int i = 0; i < C; i++) {
                // chd[cur][i] = 나 -> i
                if (chd[cur][i]) {
                    // 나의 실패링크 prv
                    int prv = fail[cur];
                    // 루트 또는 i를 가리키는 노드가 있을 때까지 실패링크를 타고 이동
                    while (prv && chd[prv][i] == 0) {
                        prv = fail[prv];
                    }
                    // 그러한 prv를 찾았고 (prv -> i)는 (나 -> i)의 실패링크가 된다
                    fail[chd[cur][i]] = chd[prv][i];
                    que.push(chd[cur][i]);
                }
            }
        }
    }

    // void solve(string s) {
    //     vector<int> cnt(n); // cnt[i] = i번째 패턴의 등장 횟수

    //     int cur = 0;
    //     // 문자열 s에서 패턴 검색
    //     for (auto i : s) {
    //         int nxt = c2i(i);

    //         while (cur && chd[cur][nxt] == 0) {
    //             cur = fail[cur];
    //         }

    //         cur = chd[cur][nxt];

    //         if (output[cur]) {
    //             ++cnt[inv[output[cur]]];
    //         }
    //     }

    //     // 패턴 등장 횟수 계산 (bfs 역순, 누적)
    //     vector<int> order;
    //     queue<int> que;
    //     que.push(0);
    //     while (sz(que)) {
    //         cur = que.front(); que.pop();
    //         order.push_back(cur);
    //         for (int i = 0; i < C; i++) {
    //             if (chd[cur][i]) {
    //                 que.push(chd[cur][i]);
    //             }
    //         }
    //     }

    //     reverse(all(order));

    //     for (auto i : order) {
    //         if (inv[i] != -1 && output[fail[i]]) {
    //             cnt[inv[output[fail[i]]]] += cnt[inv[i]];
    //         }
    //     }
    // }


    int solve(int K) {
        // dp[i][j] : i번째 문자, j에 위치할 때 매칭 개수

        vector<vector<int>> dp(K + 5, vector<int>(size + 5, minf));

        dp[0][0] = 0;

        for (int i = 0; i < K; i++) {
            for (int j = 0; j < size; j++) {
                if (dp[i][j] == minf) {
                    continue;
                }
                for (int c = 0; c < 3; c++) {

                    int cur = j;

                    while (cur && chd[cur][c] == 0) {
                        cur = fail[cur];
                    }

                    int nxt = chd[cur][c];

                    dp[i + 1][nxt] = max(dp[i + 1][nxt], dp[i][j] + match[nxt]);
                }
            }
            // for (int j = 0; j < size; j++) {
            //     cout << what[j] << ' ' << dp[i + 1][j] << endl;
            // }
            // cout << "\n\n" << endl;
        }


        return *max_element(all(dp[K]));
    }


    void clear() {
        memset(chd, 0, sizeof(int) * size * C);
        size = 1;
    }
} trie;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, K; cin >> n >> K;
    vector<string> pat(n);
    for (auto &i : pat) {
        cin >> i;
    }

    trie.init(pat);

    cout << trie.solve(K) << '\n';





    return 0;
}