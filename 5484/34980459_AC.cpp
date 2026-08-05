#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int A[255][255];
int B[255][255];



int get(int x1, int y1, int x2, int y2) {
    return A[x2][y2] - A[x1 - 1][y2] - A[x2][y1 - 1] + A[x1 - 1][y1 - 1];
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int col, row; cin >> col >> row;

    int n, k; cin >> n >> k;

    for (int i = 1; i <= n; i++) {
        int a, b; cin >> a >> b;
        ++A[b][a];
    }

    for (int i = 1; i <= row; i++) {
        for (int j = 1; j <= col; j++) {
            B[j][i] = A[i][j];
        }
    }


    for (int i = 1; i <= row; i++) {
        for (int j = 1; j <= col; j++) {
            A[i][j] += A[i - 1][j] + A[i][j - 1] - A[i - 1][j - 1];
        }
    }

    for (int i = 1; i <= col; i++) {
        for (int j = 1; j <= row; j++) {
            B[i][j] += B[i - 1][j] + B[i][j - 1] - B[i - 1][j - 1];
        }
    }

    int res = inf;


    // 가로선
    // 위 = 우하단점 기준
    // 아래 = 좌상단점 기준
    vector<int> opt(255, inf);
    for (int R = 1; R < row; R++) {

        if (R == 1) {

            // 우하단점
            for (int i = 1, j = 1; j <= col; j++) {
                for (int c = j, r = 1, cur = get(1, j, i, j);;) {
                    while (i > r && cur - get(r, c, r, j) >= k) {
                        cur -= get(r, c, r, j);
                        ++r;
                    }

                    if (cur == k) {
                        opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                    }

                    if (c == 1) {
                        break;
                    }

                    --c;

                    cur += get(r, c, i, c);
                }
            }

            // 좌상단점
            for (int i = 2; i <= row; i++) {
                for (int j = 1; j <= col; j++) {
                    for (int c = j, r = row, cur = get(i, j, row, j);;) {
                        while (r > i && cur - get(r, j, r, c) >= k) {
                            cur -= get(r, j, r, c);
                            --r;
                        }

                        if (cur == k) {
                            opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                        }

                        if (c == col) {
                            break;
                        }

                        ++c;

                        cur += get(i, c, r, c);
                    }
                }
            }


            for (int i = row; i >= 2; i--) {
                opt[i] = min(opt[i], opt[i + 1]);
            }
        }
        else {
            opt[R] = inf;

            for (int i = R, j = 1; j <= col; j++) {
                for (int c = j, r = 1, cur = get(1, j, i, j);;) {
                    while (i > r && cur - get(r, c, r, j) >= k) {
                        cur -= get(r, c, r, j);
                        ++r;
                    }

                    if (cur == k) {
                        opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                    }

                    if (c == 1) {
                        break;
                    }

                    --c;

                    cur += get(r, c, i, c);
                }
            }


            opt[R] = min(opt[R], opt[R - 1]);
        }


        res = min(res, opt[R] + opt[R + 1]);
    }

    fill(all(opt), inf);
    swap(row, col);
    memcpy(A, B, sizeof(A));

    for (int R = 1; R < row; R++) {
        if (R == 1) {

            // 우하단점
            for (int i = 1, j = 1; j <= col; j++) {
                for (int c = j, r = 1, cur = get(1, j, i, j);;) {
                    while (i > r && cur - get(r, c, r, j) >= k) {
                        cur -= get(r, c, r, j);
                        ++r;
                    }

                    if (cur == k) {
                        opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                    }

                    if (c == 1) {
                        break;
                    }

                    --c;

                    cur += get(r, c, i, c);
                }
            }

            // 좌상단점
            for (int i = 2; i <= row; i++) {
                for (int j = 1; j <= col; j++) {
                    for (int c = j, r = row, cur = get(i, j, row, j);;) {
                        while (r > i && cur - get(r, j, r, c) >= k) {
                            cur -= get(r, j, r, c);
                            --r;
                        }

                        if (cur == k) {
                            opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                        }

                        if (c == col) {
                            break;
                        }

                        ++c;

                        cur += get(i, c, r, c);
                    }


                }
            }

            for (int i = row; i >= 2; i--) {
                opt[i] = min(opt[i], opt[i + 1]);
            }
        }
        else {
            opt[R] = inf;

            for (int i = R, j = 1; j <= col; j++) {
                for (int c = j, r = 1, cur = get(1, j, i, j);;) {
                    while (i > r && cur - get(r, c, r, j) >= k) {
                        cur -= get(r, c, r, j);
                        ++r;
                    }

                    if (cur == k) {
                        opt[i] = min(opt[i], abs(r - i) + 1 + abs(j - c) + 1);
                    }

                    if (c == 1) {
                        break;
                    }

                    --c;

                    cur += get(r, c, i, c);
                }
            }

            opt[R] = min(opt[R], opt[R - 1]);
        }


        res = min(res, opt[R] + opt[R + 1]);
    }







    if (res == inf) {
        cout << "NO" << '\n';
    }
    else {
        cout << res * 2 << '\n';
    }


    return 0;
}