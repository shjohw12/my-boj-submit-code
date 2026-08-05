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
            if ('A' <= S[i] && S[i] <= 'Z') {
                score += 4;
            }
            else if (('a' <= S[i] && S[i] <= 'z') || ('0' <= S[i] && S[i] <= '9')) {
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