#include<bits/stdc++.h>

using namespace std;

char d[] = {'N', 'E', 'S', 'W'};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int x = 0;

    for (int i = 0; i < 10; i++) {
        int t;
        cin >> t;
        if (t == 1) {
            x += 1;
        } else if (t == 2) {
            x += 2;
        } else if (t == 3) {
            x += 3;
        } else {
            throw;
        }
    }
    
    cout << d[x % 4] << '\n';
    return 0;
}