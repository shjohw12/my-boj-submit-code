#include<bits/stdc++.h>

using namespace std;

// [남은 시간][마지막 도둑]
int dp[2001][501];

pair<int, int> get(int x, int y, int t, int d) {
    if (d == 0) {
        x += t;
    } else if (d == 1) {
        y -= t;
    } else if (d == 2) {
        x -= t;
    } else {
        y += t;
    }

    return {x, y};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int t;
    cin >> t;

    t *= 2;

    struct info {
        int x;
        int y;
        int c;
        int d;
    };

    vector<info> arr(n + 1);

    for (int i = 1; i <= n; i++) {
        auto &v = arr[i];
        cin >> v.x >> v.y >> v.c >> v.d;
        v.x *= 2;
        v.y *= 2;
    }

    int res = 0;

    memset(dp, -1, sizeof(dp));
    for (int i = 0; i < 2001; i++) {
        dp[i][0] = 0;
    }

    // 남은 시간
    for (int i = t; i >= 1; i--) {
        // j==0은 아무 도둑도 잡지 못한 상태 -> 초기 위치

        for (int j = 0; j <= n; j++) {
            if (dp[i][j] == -1) {
                continue;
            }

            int cur_x = 0;
            int cur_y = 0;

            // t - i - 2 만큼 이동
            if (j != 0) {
                int elapsed = t - i - 2;
                tie(cur_x, cur_y) = get(arr[j].x, arr[j].y, elapsed, arr[j].d);
            }

            // 도둑 k를 잡을 수 있는가 ?
            for (int k = 1; k <= n; k++) {
                int my_x = cur_x;
                int my_y = cur_y;

                int you_x = arr[k].x;
                int you_y = arr[k].y;

                if (arr[k].d == 0) {
                    you_x += t - i;
                } else if (arr[k].d == 1) {
                    you_y -= t - i;
                } else if (arr[k].d == 2) {
                    you_x -= t - i;
                } else {
                    you_y += t - i;
                }

                int elapsed = 0;

                if (arr[k].d == 0 || arr[k].d == 2) {
                    // y좌표를 맞춤
                    elapsed += abs(my_y - you_y);
                    my_y = you_y;
                    you_x += arr[k].d == 0 ? elapsed : -elapsed;

                    if (arr[k].d == 0 && my_x < you_x) {
                        continue;
                    }
                    if (arr[k].d == 2 && you_x < my_x) {
                        continue;
                    }

                    elapsed += abs(you_x - my_x) / 2;

                    if (elapsed + 2 > i) {
                        continue;
                    }

                    dp[i - elapsed - 2][k] = max(dp[i - elapsed - 2][k], dp[i][j] + arr[k].c);
                    res = max(res, dp[i - elapsed - 2][k]);
                } else {
                    // x좌표를 맞춤
                    elapsed += abs(my_x - you_x);
                    my_x = you_x;
                    you_y += arr[k].d == 1 ? -elapsed : elapsed;

                    if (arr[k].d == 1 && my_y > you_y) {
                        continue;
                    }
                    if (arr[k].d == 3 && you_y > my_y) {
                        continue;
                    }

                    elapsed += abs(you_y - my_y) / 2;

                    if (elapsed + 2 > i) {
                        continue;
                    }

                    dp[i - elapsed - 2][k] = max(dp[i - elapsed - 2][k], dp[i][j] + arr[k].c);
                    res = max(res, dp[i - elapsed - 2][k]);
                }
            }


        }


    }


    cout << res << '\n';


    return 0;
}
