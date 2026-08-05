#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, W; cin >> N >> W;

    vector<string> grid(7);

    vector<tuple<int, int, int, int>> Ord;
    vector<tuple<int, int, int, int, string>> ORD;

    while (N--) {
        string user; cin >> user;

        for (int i = 0; i < 7; i++) {
            cin >> grid[i];
        }

        int str = 0;
        int frz = 0;
        int start = 9999;

        int fail = 0;

        vector<tuple<int, int, int>> ord;
        ord.emplace_back(-str, frz, start);

        for (int j = 0; j < W; j++) {
            for (int i = 0; i < 7; i++) {
                if (grid[i][j] == 'X') {
                    str = 0;
                    frz = 0;
                    ++fail;
                }
                else if (grid[i][j] == 'O') {
                    if (str == 0) {
                        frz = 0;
                        start = j * 7 + i;
                    }
                    ++str;
                }
                else {
                    ++frz;
                }

                ord.emplace_back(-str, frz, start);
            }
        }

        sort(ord.begin(), ord.end());
        auto [Str, Frz, Start] = ord[0];

        Ord.emplace_back(Str, Frz, Start, fail);
        ORD.emplace_back(Str, Frz, Start, fail, user);
    }

    sort(Ord.begin(), Ord.end());
    sort(ORD.begin(), ORD.end());

    int rnk = 1;

    for (int i = 0; i < ORD.size(); i++) {
        auto [_, __, ___, ____, user] = ORD[i];
        if (i > 0 && Ord[i] != Ord[i - 1]) {
            ++rnk;
        }
        cout << rnk << ". " << user << '\n';
    }



    return 0;
}