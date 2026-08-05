#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int n;

void f(string cur, int len) {
    if (n==len) {
        cout << cur;
        exit(0);
    }
    for (int i=0; i<3; i++) {
        string tmp = cur; tmp.pb('1'+i);
        bool flag = true;
        for (int j=1; j<=tmp.size()/2; j++) {
            if (tmp.substr(tmp.size()-2*j, j) == tmp.substr(tmp.size()-j, j)) {
                flag = false;
                break;
            }
        }
        if (flag) f(tmp, len+1);
    }
}

int main() {
    scanf("%d", &n);
    f("1", 1);
    return 0;
}