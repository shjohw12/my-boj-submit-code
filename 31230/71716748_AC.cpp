#include<bits/stdc++.h>

using namespace std;

const long long INF = 1e18;

int N, M, A, B;
vector<vector<pair<int, int>>> adj;
priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

vector<long long> dijk(int start) {
    vector<long long> dist(N, INF);
    dist[start] = 0;
    pq.emplace(0, start);

    while (!pq.empty()) {
        auto [d, cur] = pq.top();
        pq.pop();

        if (dist[cur] != d) {
            continue;
        }

        for (auto [nxt, w]: adj[cur]) {
            if (dist[nxt] > d + w) {
                dist[nxt] = d + w;
                pq.emplace(dist[nxt], nxt);
            }
        }
    }

    return dist;
}

void Main(int testCase) {
    cin >> N >> M >> A >> B;
    --A, --B;

    adj.resize(N);

    for (int i = 0; i < M; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        --a, --b;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    auto dist1 = dijk(A);
    auto dist2 = dijk(B);

    auto mind = dist1[B];

    vector<int> res;

    for (int i = 0; i < N; i++) {
        if (dist1[i] + dist2[i] == mind) {
            res.push_back(i);
        }
    }

    cout << (int) ((res).size()) << '\n';

    for (auto x: res) {
        cout << x + 1 << ' ';
    }


    cout << '\n';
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
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}