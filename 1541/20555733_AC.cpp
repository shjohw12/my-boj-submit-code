#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

vector <int> value;
vector <bool> neg;

int main() {
    int a;
    scanf("%d", &a);
    value.pb(a);
    char ch;
    while ((ch = getchar()) != '\n') {
        neg.pb((ch == '-') ? true : false);
        scanf("%d", &a);
        value.pb(a);
    }
    for (int i = 0; i < value.size() - 1; i++) {
        if (neg[i]) {
            for (int j = i+1; j < value.size(); j++) {
                if (value[j] > 0) value[j] = -value[j];
            }
            break;
        }
    }
    int res = 0;
    for (int a : value) res += a;
    printf("%d", res);
    return 0;
}