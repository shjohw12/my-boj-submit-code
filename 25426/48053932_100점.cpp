#include<bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<pair<int, int>> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i].first >> A[i].second;
    }

#define all(x) (x).begin(),(x).end()

    sort(all(A));


    long long res = 0;

    for (int i = 0; i < n; i++) {
        res += (A[i].first * (long long)(i + 1)) + A[i].second;

        // cout << "##" << res << endl;
    }

    cout << res << '\n';




    return 0;
}
