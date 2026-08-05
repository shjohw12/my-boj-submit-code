#include<bits/stdc++.h>

using namespace std;

const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

int N;
char grid[30][30];
bool vis[30][30];

int cnt;

void dfs(int x, int y) {
    vis[x][y] = true;
    ++cnt;
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (!vis[nx][ny] && grid[nx][ny] == '1') {
            dfs(nx, ny);
        }
    }
}

void Main(int testCase) {
    cin >> N;
    for (int i = 1; i <= N; i++) {
        cin >> (grid[i] + 1);
    }

    vector<int> res;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            if (!vis[i][j] && grid[i][j] == '1') {
                cnt = 0;
                dfs(i, j);
                res.push_back(cnt);
            }
        }
    }

    sort((res).begin(), (res).end());

    cout << (int) ((res).size()) << '\n';
    for (auto x: res) {
        cout << x << '\n';
    }
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}