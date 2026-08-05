#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int sq = sqrt(300300);


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, Q; cin >> n >> Q;
    string s, t; cin >> s >> t;
    vector<int> A(n), B(n);

    for (int i = 0; i < n; i++) {
        A[i] = s[i] - '0';
        B[i] = t[i] - '0';
    }

    reverse(all(A));
    reverse(all(B));

    vector<int> C(n + 1);

    for (int i = 0; i < n; i++) {
        C[i] += A[i] + B[i];
        if (C[i] >= 10) {
            C[i] -= 10;
            ++C[i + 1];
        }
    }

    vector<int> zmrl(sq + 5);
    vector<vector<int>> Cnt(sq + 5, vector<int>(10));

    for (int i = 0; i <= n; i++) {
        zmrl[i / sq]++;
        Cnt[i / sq][C[i]]++;
    }


    while (Q--) {
        char c; cin >> c;
        int x, y; cin >> x >> y;
        --x;

        int d = y - (c == 'A' ? A[x] : B[x]);
        if (c == 'A') A[x] = y;
        else if (c == 'B') B[x] = y;

        if (d == 0) {
            cout << 0 << '\n';
            continue;
        }

        Cnt[x / sq][C[x]]--;
        C[x] += d;


        if (C[x] >= 10) {
            C[x] -= 10;
            Cnt[x / sq][C[x]]++;
            // x+1, ... , n 에서 9999 k 인것을 0000 k+1

            int th = (x + 1) % sq;

            int i = x + 1;

            bool flag = 1;
            // 9999이면 flag 1, i에 1더해준다

            if (th) {
                int ii = i / sq;
                bool chk = 0;
                int jj = -1;
                for (int j = 0; j < 10; j++) {
                    if (Cnt[ii][j] == zmrl[ii]) {
                        chk = 1;
                        jj = j;
                        break;
                    }
                }
                if (chk) {
                    for (int j = ii * sq; j < ii * sq + sq && j <= n; j++) {
                        C[j] = jj;
                    }
                }
            }

            while (i <= n) {
                if (th == 0 || th == sq) break;

                if (C[i] == 9) {
                    Cnt[i / sq][9]--;
                    Cnt[i / sq][0]++;
                    C[i] = 0;
                }
                else {
                    Cnt[i / sq][C[i]]--;
                    Cnt[i / sq][C[i] + 1]++;
                    ++C[i];
                    flag = 0;
                    break;
                }

                ++th;
                ++i;
            }

            while (flag && i <= n) {
                if (Cnt[i / sq][9] == zmrl[i / sq]) {
                    Cnt[i / sq][9] = 0;
                    Cnt[i / sq][0] = zmrl[i / sq];
                    i += sq;
                }
                else {
                    flag = 0;
                    int ii = i / sq;
                    bool chk = 0;

                    int jj = -1;
                    for (int j = 0; j < 10; j++) {
                        if (Cnt[ii][j] == zmrl[ii]) {
                            chk = 1;
                            jj = j;
                            break;
                        }
                    }

                    if (chk) {
                        for (int j = i; j < i + sq && j <= n; j++) {
                            C[j] = jj;
                        }
                    }

                    for (int tt = 0;; i++, tt++) {
                        assert(tt <= 500);
                        assert(i <= n);

                        if (C[i] == 9) {
                            Cnt[i / sq][9]--;
                            Cnt[i / sq][0]++;
                            C[i] = 0;
                        }
                        else {
                            Cnt[i / sq][C[i]]--;
                            Cnt[i / sq][C[i] + 1]++;
                            ++C[i];
                            break;
                        }
                    }
                }
            }

            assert(i <= n);

            cout << abs(i - x) + 1 << '\n';
        }
        else if (C[x] < 0) {
            C[x] += 10;
            Cnt[x / sq][C[x]]++;
            // 0, ... , x-1에서 k 0000 인것을 k-1 9999로


            int th = (x + 1) % sq;

            int i = x + 1;

            bool flag = 1;
            // 0000이면 flag 1, i에 1더해준다

            if (th) {
                int ii = i / sq;
                bool chk = 0;
                int jj = -1;
                for (int j = 0; j < 10; j++) {
                    if (Cnt[ii][j] == zmrl[ii]) {
                        chk = 1;
                        jj = j;
                        break;
                    }
                }
                if (chk) {
                    for (int j = ii * sq; j < ii * sq + sq && j <= n; j++) {
                        C[j] = jj;
                    }
                }
            }

            while (i <= n) {
                if (th == 0 || th == sq) break;

                if (C[i] == 0) {
                    Cnt[i / sq][0]--;
                    Cnt[i / sq][9]++;
                    C[i] = 9;
                }
                else {
                    Cnt[i / sq][C[i]]--;
                    Cnt[i / sq][C[i] - 1]++;
                    --C[i];
                    flag = 0;
                    break;
                }

                ++th;
                ++i;
            }

            while (flag && i <= n) {
                if (Cnt[i / sq][0] == zmrl[i / sq]) {
                    Cnt[i / sq][0] = 0;
                    Cnt[i / sq][9] = zmrl[i / sq];
                    i += sq;
                }
                else {
                    flag = 0;
                    int ii = i / sq;
                    bool chk = 0;

                    int jj = -1;
                    for (int j = 0; j < 10; j++) {
                        if (Cnt[ii][j] == zmrl[ii]) {
                            chk = 1;
                            jj = j;
                            break;
                        }
                    }

                    if (chk) {
                        for (int j = i; j < i + sq && j <= n; j++) {
                            C[j] = jj;
                        }
                    }

                    for (int tt = 0;; i++, tt++) {
                        assert(tt <= 500);
                        assert(i <= n);

                        if (C[i] == 0) {
                            Cnt[i / sq][0]--;
                            Cnt[i / sq][9]++;
                            C[i] = 9;
                        }
                        else {
                            Cnt[i / sq][C[i]]--;
                            Cnt[i / sq][C[i] - 1]++;
                            --C[i];
                            break;
                        }
                    }
                }
            }

            assert(i <= n);
            cout << abs(i - x) + 1 << '\n';
        }
        else {
            Cnt[x / sq][C[x]]++;
            cout << 1 << '\n';
        }
    }


    return 0;
}

// 674_261
// C$3gg$rZfy$4bdzb