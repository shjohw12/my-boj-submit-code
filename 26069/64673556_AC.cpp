#include<bits/stdc++.h>

using namespace std;

void Pre() {}

const string chong = "ChongChong";

void Main(int testCase) {
    int n;
    cin >> n;

    set<string> se;
    se.insert(chong);
    while (n--) {
        string a, b;
        cin >> a >> b;
        if (se.count(a) > 0) {
            se.insert(b);
        } else if (se.count(b) > 0) {
            se.insert(a);
        }
    }


    cout << (int) ((se).size()) << '\n';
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