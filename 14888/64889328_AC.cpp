#include<bits/stdc++.h>

using namespace std;

void Pre() {}

int N;
int A[11];
int cnt[4];
vector<int> pick;

int min_ans = 1e9;
int max_ans = -1e9;

void solve(int x) {
    if (x == N - 1) {
        int res = A[0];
        for (int i = 0; i < N - 1; i++) {
            int cur = A[i + 1];
            if (pick[i] == 0) {
                res += cur;
            } else if (pick[i] == 1) {
                res -= cur;
            } else if (pick[i] == 2) {
                res *= cur;
            } else {
                res /= cur;
            }
        }
        min_ans = min(min_ans, res);
        max_ans = max(max_ans, res);
        return;
    }

    for (int i = 0; i < 4; i++) {
        if (cnt[i] == 0) {
            continue;
        }
        cnt[i]--;
        pick.push_back(i);
        solve(x + 1);
        pick.pop_back();
        cnt[i]++;
    }
}

void Main(int testCase) {
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
    for (int i = 0; i < 4; i++) {
        cin >> cnt[i];
    }
    solve(0);
    cout << max_ans << '\n' << min_ans << '\n';
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    Pre();
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}