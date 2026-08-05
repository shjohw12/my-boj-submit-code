#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    vector<string> v;

    v.push_back("Never gonna give you up");
    v.push_back("Never gonna let you down");
    v.push_back("Never gonna run around and desert you");
    v.push_back("Never gonna make you cry");
    v.push_back("Never gonna say goodbye");
    v.push_back("Never gonna tell a lie and hurt you");
    v.push_back("Never gonna stop");


    bool ok = true;
    int N;
    cin >> N;
    cin >> ws;
    while (N--) {
        string S;
        getline(cin, S);

        if (find(v.begin(), v.end(), S) == v.end()) {
            ok = false;
            break;
        }
    }

    cout << (ok ? "No" : "Yes") << '\n';

    return 0;
}