#include<bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<int> cnt(10010);
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        ++cnt[a];
    }
    for (int i = 0; i < 10010; i++) {
        while (cnt[i]--) {
            cout << i << '\n';
        }
    }

    return 0;
}