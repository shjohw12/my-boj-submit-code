#include<bits/stdc++.h>
 
using namespace std;
 
int N, Q;
vector<int> A;
 
array<int, 10010> cnt;
 
void Main(int testCase) {
    cin >> N >> Q;
 
    A.resize(N);
    for (auto &x: A) {
        cin >> x;
        cnt[x]++;
    }
 
    while (Q--) {
        int t, x;
        cin >> t >> x;
        if (t == 1) {
            if (x == 0) {
                cout << (cnt[0] == 0 ? 0 : 1) << '\n';
            } else {
                bool ok = false;
                for (int i = 1; i * i <= x; i++) {
                    if (x % i == 0 && x / i <= 10000) {
                        if (i * i == x) {
                            if (cnt[i] > 1) {
                                ok = true;
                                break;
                            }
                        } else {
                            if (cnt[i] > 0 && cnt[x / i] > 0) {
                                ok = true;
                                break;
                            }
                        }
                    }
                }
                cout << (ok ? 1 : 0) << '\n';
            }
        } else {
            --x;
            cnt[A[x]]--;
            A[x] = 0;
            cnt[A[x]]++;
        }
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