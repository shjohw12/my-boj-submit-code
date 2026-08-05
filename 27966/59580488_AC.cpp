#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    cout << (long long)(n - 1) * (n - 1) << '\n';
    for (int i = 0; i < n - 1; i++) {
        cout << "1 " << i + 2 << '\n';
    }
    return 0;
}