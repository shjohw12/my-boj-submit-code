#include<bits/stdc++.h>
using namespace std;

int main() {
    // ios::sync_with_stdio(0);
    // cin.tie(0);

    int h, m;
    scanf("%d:%d", &h, &m);
    m += h * 60;
    int in = m;

    scanf("%d:%d", &h, &m);
    m += h * 60;
    int out = m;

    int N, T;
    scanf("%d%d", &N, &T);

    int cur = in;
    int day = 0;

    while (N--) {
        if (cur + T >= out) {
            ++day;
            cur = in;
        }

        cur += T;
    }

    if (cur + T >= out) {
        ++day;
        cur = in;
    }

    cout << day << '\n';
    cur += T;
    printf("%02d:%02d", cur / 60, cur % 60);


    return 0;
}