#include<bits/stdc++.h>

using namespace std;

class SuffixArray {
private:
    int N, d;
    vector<int> sa, rnk, tmp, lcp;

public:
    SuffixArray(string &s) : N((int) ((s).size())), d(1), sa(N), rnk(N), tmp(N), lcp(N) {
        auto cmp = [&](int i, int j) {
            if (rnk[i] != rnk[j]) {
                return rnk[i] < rnk[j];
            }
            if (i + d < N && j + d < N) {
                return rnk[i + d] < rnk[j + d];
            }
            return i > j;
        };

        // init
        iota((sa).begin(), (sa).end(), 0);
        for (int i = 0; i < N; i++) {
            rnk[i] = s[i];
        }

        // construct suffix array
        do {
            sort((sa).begin(), (sa).end(), cmp);
            tmp[0] = 0;
            for (int i = 0; i < N - 1; i++) {
                tmp[i + 1] = tmp[i] + cmp(sa[i], sa[i + 1]);
            }
            for (int i = 0; i < N; i++) {
                rnk[sa[i]] = tmp[i];
            }
            d *= 2;
        } while (rnk[sa[N - 1]] != N - 1);

        // construct lcp
        for (int i = 0, k = 0; i < N; i++) {
            if (rnk[i] == N - 1) {
                continue;
            }
            int j = sa[rnk[i] + 1];
            while (i + k < N && j + k < N && s[i + k] == s[j + k]) {
                ++k;
            }
            lcp[rnk[i]] = k;
            if (k > 0) {
                --k;
            }
        }
    }

    int solve() {
        return *max_element((lcp).begin(), (lcp).end());
    }
};

int N;
string s;

void Main(int testCase) {
    cin >> N >> s;
    auto sa = SuffixArray(s);
    cout << sa.solve() << '\n';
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