#include<bits/stdc++.h>
using namespace std;

int main() {
    int n,h; scanf("%d%d", &n,&h);

    vector<int> down, up;

    for (int i=1; i<=n; i++) {
        // 홀수
        int a; scanf("%d", &a);
        if (i%2 == 1) {
            down.push_back(a);
        }
        // 짝수
        else {
            up.push_back(a);
        }
    }

    sort(down.begin(), down.end());
    sort(up.begin(), up.end());

    int result_min = n, result_cnt = 0;

    for (int i=1; i<=h; i++) {
        // 위쪽 장애물에서 i 이상인 것
        int cnt = up.end() - lower_bound(up.begin(), up.end(), i);
        // 아래쪽 장애물에서 h+1-i 이상인 것
        cnt += down.end() - lower_bound(down.begin(), down.end(), h+1-i);

        if (cnt < result_min) {
            result_min = cnt;
            result_cnt = 1;
        }
        else if (cnt == result_min) {
            result_cnt++;
        }
    }

    printf("%d %d\n", result_min, result_cnt);
    return 0;
}