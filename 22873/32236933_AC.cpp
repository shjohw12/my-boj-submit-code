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

        int chk = -1;
        for (int j = 0, xx = x / sq; j < 10; j++) {
            if (Cnt[xx][j] == zmrl[xx]) {
                chk = j;
                break;
            }
        }

        if (~chk) {
            for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                C[i] = chk;
            }
        }

        Cnt[x / sq][C[x]]--;
        C[x] += d;

        int xxx = x;

        if (C[x] >= 10) {
            C[x] -= 10;
            Cnt[x / sq][C[x]]++;

            ++x;
            int th = x % sq;
            bool flag = 1;

            chk = -1;
            for (int j = 0, xx = x / sq; j < 10; j++) {
                if (Cnt[xx][j] == zmrl[xx]) {
                    chk = j;
                    break;
                }
            }

            if (~chk) {
                for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                    C[i] = chk;
                }
            }

            while (1) {
                if (th == 0 || th == sq) break;

                if (C[x] == 9) {
                    Cnt[x / sq][9]--;
                    Cnt[x / sq][0]++;
                    C[x] = 0;
                }
                else {
                    flag = 0;
                    Cnt[x / sq][C[x]]--;
                    Cnt[x / sq][C[x] + 1]++;
                    ++C[x];
                    break;
                }

                ++th;
                ++x;
            }

            while (flag) {
                if (Cnt[x / sq][9] == zmrl[x / sq]) {
                    Cnt[x / sq][9] = 0;
                    Cnt[x / sq][0] = zmrl[x / sq];
                    x += sq;
                }
                else {
                    flag = 0;
                    chk = -1;

                    for (int j = 0, xx = x / sq; j < 10; j++) {
                        if (Cnt[xx][j] == zmrl[xx]) {
                            chk = j;
                            break;
                        }
                    }

                    if (~chk) {
                        for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                            C[i] = chk;
                        }
                    }

                    while (1) {
                        if (C[x] == 9) {
                            Cnt[x / sq][9]--;
                            Cnt[x / sq][0]++;
                            C[x] = 0;
                            ++x;
                        }
                        else {
                            Cnt[x / sq][C[x]]--;
                            Cnt[x / sq][C[x] + 1]++;
                            ++C[x];
                            break;
                        }
                    }
                }
            }

            cout << abs(xxx - x) + 1 << '\n';
        }
        else if (C[x] < 0) {
            C[x] += 10;
            Cnt[x / sq][C[x]]++;

            ++x;
            int th = x % sq;
            bool flag = 1;

            chk = -1;
            for (int j = 0, xx = x / sq; j < 10; j++) {
                if (Cnt[xx][j] == zmrl[xx]) {
                    chk = j;
                    break;
                }
            }

            if (~chk) {
                for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                    C[i] = chk;
                }
            }

            while (1) {
                if (th == 0 || th == sq) break;

                if (C[x] == 0) {
                    Cnt[x / sq][0]--;
                    Cnt[x / sq][9]++;
                    C[x] = 9;
                }
                else {
                    flag = 0;
                    Cnt[x / sq][C[x]]--;
                    Cnt[x / sq][C[x] - 1]++;
                    --C[x];
                    break;
                }

                ++th;
                ++x;
            }

            while (flag) {
                if (Cnt[x / sq][0] == zmrl[x / sq]) {
                    Cnt[x / sq][0] = 0;
                    Cnt[x / sq][9] = zmrl[x / sq];
                    x += sq;
                }
                else {
                    flag = 0;
                    chk = -1;

                    for (int j = 0, xx = x / sq; j < 10; j++) {
                        if (Cnt[xx][j] == zmrl[xx]) {
                            chk = j;
                            break;
                        }
                    }

                    if (~chk) {
                        for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                            C[i] = chk;
                        }
                    }

                    while (1) {
                        if (C[x] == 0) {
                            Cnt[x / sq][0]--;
                            Cnt[x / sq][9]++;
                            C[x] = 9;
                            ++x;
                        }
                        else {
                            Cnt[x / sq][C[x]]--;
                            Cnt[x / sq][C[x] - 1]++;
                            --C[x];
                            break;
                        }
                    }
                }
            }

            cout << abs(xxx - x) + 1 << '\n';
        }
        else {
            Cnt[x / sq][C[x]]++;
            chk = -1;

            for (int j = 0, xx = x / sq; j < 10; j++) {
                if (Cnt[xx][j] == zmrl[xx]) {
                    chk = j;
                    break;
                }
            }

            if (~chk) {
                for (int i = x / sq * sq; i < x / sq * sq + sq && i <= n; i++) {
                    C[i] = chk;
                }
            }


            cout << 1 << '\n';
        }
    }


    return 0;
}

// 674_261
// C$3gg$rZfy$4bdzb