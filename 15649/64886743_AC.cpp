#include<bits/stdc++.h>

using namespace std;

void Pre() {}


int N, M;
vector<int> pick;

// y개 고르기
void solve(int y) {
    if (y == 0) {
        for (auto x: pick) {
            cout << x << ' ';
        }
        cout << '\n';
        return;
    }
    for (int i = 1; i <= N; i++) {
        if (count((pick).begin(), (pick).end(), i) > 0) {
            continue;
        }
        pick.push_back(i);
        solve(y - 1);
        pick.pop_back();
    }
}


void Main(int testCase) {
    cin >> N >> M;
    solve(M);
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