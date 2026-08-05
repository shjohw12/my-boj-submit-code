#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int S;
    int N, M;
    cin >> S >> N >> M;
    N += M;

    int U = 0;

    while (N--) {
        int t; cin >> t;
        if (t == 1) {
            if (S == U) {
                S *= 2;
            }
            ++U;
        }
        else {
            --U;
        }
    }


    cout << S << '\n';


    return 0;
}