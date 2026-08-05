#include<bits/stdc++.h>
using namespace std;

const string target = "BRONZESILVER";

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int J, N;
    cin >> J >> N;
    cin >> ws;

    int res = 0;

    while (N--) {
        string S;
        getline(cin, S);
        int score = 0;
        for (int i = 0; i < S.size(); i++) {
            if (isalpha(S[i]) == 1) {
                score += 4;
            }
            else if (isalpha(S[i]) == 2 || isdigit(S[i])) {
                score += 2;
            }
            else if (S[i] == ' ') {
                score += 1;
            }
        }

        if (score <= J) {
            ++res;
        }
    }

    cout << res << '\n';


    return 0;
}