#include<bits/stdc++.h>

using namespace std;

void Pre() {}

int cnt;

int recursion(string &s, int l, int r) {
    ++cnt;
    if (l >= r) return 1;
    else if (s[l] != s[r]) return 0;
    else return recursion(s, l + 1, r - 1);
}

int isPalindrome(string &s) {
    return recursion(s, 0, (int) ((s).size()) - 1);
}

void Main(int testCase) {
    string s;
    cin >> s;
    cnt = 0;
    cout << isPalindrome(s) << ' ' << cnt << '\n';
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    cin >> TestCase;
    Pre();
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}