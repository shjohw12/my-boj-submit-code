#include <bits/stdc++.h>

using namespace std;

vector<int> a;
int s[100001];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k, num;
    int max = -1e9;

    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        cin >> num;
        a.push_back(num);
    }

    for (int i = 0; i < k; i++) {
        s[0] += a[i];
    }

    max = s[0];

    for (int i = 1; i < n - k + 1; i++) {
        s[i] = s[i - 1] - a[i - 1] + a[k + i - 1];
        if (s[i] > max) max = s[i];
    }

    cout << max;

    return 0;
}