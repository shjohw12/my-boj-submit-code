#include<bits/stdc++.h>

using namespace std;

int N, Q;
vector<int> m;
vector<int> lef;

void Main(int testCase) {

    cin >> N >> Q;

    m.resize(N);
    for (auto &x: m) {
        cin >> x;
    }
    lef = m;


    set<int> se;
    for (int i = N - 1; i >= 0; i--) {
        se.insert(i);
    }

    for (int q = 0; q < Q; q++) {
        int t;
        cin >> t;
        if (t == 1) {
            int id;
            int x;
            cin >> id >> x;
            --id;
            auto it = se.lower_bound(id);
            while (it != se.end() && x > 0) {
                int cur = *it;
                if (lef[cur] <= x) {
                    x -= lef[cur];
                    lef[cur] = 0;
                    it = se.erase(it);
                } else {
                    lef[cur] -= x;
                    break;
                }
            }
        } else if (t == 2) {
            int id;
            cin >> id;
            --id;
            cout << m[id] - lef[id] << '\n';
        } else throw;
    }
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