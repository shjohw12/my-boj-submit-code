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
char str[155];
bool dp[155][7];

bool f(int idx, int state) {
    if (dp[idx][state]) return false;
    if (idx == n) {
        if (state == 4 || state == 6) return true;
        return false;
    }
    bool ret = true;
    if (state == 1) {
        if (str[idx+1] == '1') ret = false;
        else {
            ret = f(idx+1, 2);
        }
    }
    else if (state == 2) {
        if (str[idx+1] == '1') ret = false;
        else {
            ret = f(idx+1, 3);
        }
    }
    else if (state == 3) {
        if (str[idx+1] == '0') ret = f(idx+1, 3);
        else ret = f(idx+1, 4);
    }
    else if (state == 4) {
        if (str[idx+1] == '0') ret = f(idx+1, 5);
        else {
            ret = f(idx+1, 1);
            if (!ret) ret = f(idx+1, 4);
        }
    }
    else if (state == 5) {
        if (str[idx+1] == '0') ret = false;
        else ret = f(idx+1, 6);
    }
    else {
        if (str[idx+1] == '0') ret = f(idx+1, 5);
        else ret = f(idx+1, 1);
    }
    if (!ret) dp[idx][state] = true;
    return ret;
}

int main() {
    scanf("%s", str+1);
    n = strlen(str+1);
    printf("%s\n", (str[1]=='0'?f(1,5):f(1,1)) ? "SUBMARINE" : "NOISE");
    return 0;
}