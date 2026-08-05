#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N; cin >> N;

    long long W = 0;
    long long V = 0;

    for (int n = 0; n < N; n++) {
        char type; cin >> type;

        int w, h, l; cin >> w >> h >> l;

        if (type == 'A') {
            int cnt = (w / 12) * (h / 12) * (l / 12);
            W += 500 * cnt + 1000;
            V += cnt;
        }
        else {
            W += 6000;
        }
    }

    V *= 4000;


    cout << W << '\n' << V << '\n';



    return 0;
}