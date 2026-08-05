#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int w, h, R; cin >> w >> h >> R;

    int res = 0;

    for (int y = -R; y <= R; y++) {
        int right = -1;
        int left = 1e9;

        for (int le = -1e9, ri = -1; le <= ri;) {
            int mid = (le + ri) / 2;

            if (y * y + mid * mid <= R * R) {
                left = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        res += max(0LL, right - left + 1);


        if (y < 0) {
            left = 0, right = -1e9;
            for (int le = 0, ri = 1e9; le <= ri;) {
                int mid = (le + ri) / 2;

                if (y * y + mid * mid <= R * R) {
                    right = mid;
                    le = mid + 1;
                }
                else {
                    ri = mid - 1;
                }
            }
            res += max(0LL, right - left + 1);
        }
        else if (y >= 0 && y <= h) {
            bool flag = 0;

            if (R > w) {
                if (y * y + 1 <= (R - w) * (R - w)) {
                    flag = 1;
                }
            }

            if (R > h) {
                if ((w + 1) * (w + 1) + (y - h) * (y - h) <= (R - h) * (R - h)) {
                    flag = 1;
                }
            }

            if (flag == 0) {
                continue;
            }



            left = w + 1, right = -1e9;

            for (int le = w + 1, ri = 1e9; le <= ri;) {
                int mid = (le + ri) / 2;

                bool ok = 0;

                if (R > w) {
                    if ((w - mid) * (w - mid) + y * y <= (R - w) * (R - w)) {
                        ok = 1;
                    }
                }

                if (R > h) {
                    if (mid * mid + (h - y) * (h - y) <= (R - h) * (R - h)) {
                        ok = 1;
                    }
                }

                if (ok) {
                    right = mid;
                    le = mid + 1;
                }
                else {
                    ri = mid - 1;
                }
            }

            res += max(0LL, right - left + 1);
        }
        // y > h
        else {


            // 0 ~ w 범위는 위로 가는거

            if (R >= y) {
                left = 0, right = -1e9;


                for (int le = 0, ri = w; le <= ri;) {
                    int mid = (le + ri) / 2;

                    if (mid * mid + (h - y) * (h - y) <= (R - h) * (R - h)) {
                        right = mid;
                        le = mid + 1;
                    }
                    else {
                        ri = mid - 1;
                    }
                }

                res += max(0LL, right - left + 1);
            }


            bool flag = 0;

            if (R > w) {
                if (y * y + 1 <= (R - w) * (R - w)) {
                    flag = 1;
                }
            }

            if (R > h) {
                if ((w + 1) * (w + 1) + (y - h) * (y - h) <= (R - h) * (R - h)) {
                    flag = 1;
                }
            }

            if (flag == 0) {
                continue;
            }


            left = w + 1, right = -1e9;

            for (int le = w + 1, ri = 1e9; le <= ri;) {
                int mid = (le + ri) / 2;

                bool ok = 0;

                if (R > w) {
                    if ((w - mid) * (w - mid) + y * y <= (R - w) * (R - w)) {
                        ok = 1;
                    }
                }

                if (R > h) {
                    if (mid * mid + (h - y) * (h - y) <= (R - h) * (R - h)) {
                        ok = 1;
                    }
                }

                if (ok) {
                    right = mid;
                    le = mid + 1;
                }
                else {
                    ri = mid - 1;
                }
            }

            res += max(0LL, right - left + 1);

        }
    }

    cout << res << '\n';






    return 0;
}