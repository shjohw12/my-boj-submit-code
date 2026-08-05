#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

char C[4][2];
map <char, int> M;
int main() {
    M['I'] = 1;
    M['V'] = 5;
    M['X'] = 10;
    M['L'] = 50;
    M['C'] = 100;
    M['D'] = 500;
    M['M'] = 1000;
    C[0][0] = 'I', C[0][1] = 'V', C[1][0] = 'X', C[1][1] = 'L', C[2][0] = 'C', C[2][1] = 'D', C[3][0] = 'M';
    string s1, s2;
    cin >> s1 >> s2;
    int sum = 0;
    for (int i=0; i<s1.size(); i++) {
        if (i<s1.size()-1 && M[s1[i+1]] > M[s1[i]]) {
            sum += M[s1[i+1]] - M[s1[i++]];
            continue;
        }
        sum += M[s1[i]];
    }
    for (int i=0; i<s2.size(); i++) {
        if (i<s2.size()-1 && M[s2[i+1]] > M[s2[i]]) {
            sum += M[s2[i+1]] - M[s2[i++]];
            continue;
        }
        sum += M[s2[i]];
    }
    cout << sum << '\n';
    string s = to_string(sum);
    for (int i=s.size()-1; i>=0; i--) {
        int cur=s[s.size()-1-i]-'0';
        if (cur <= 3) {
            while (cur--) cout << C[i][0];
            continue;
        }
        if (cur == 4) {
            cout << C[i][0] << C[i][1];
            continue;
        }
        if (cur == 9) {
            cout << C[i][0] << C[i+1][0];
            continue;
        }
        cout << C[i][1];
        cur -= 5;
        while (cur--) cout << C[i][0];
    }
    return 0;
}