#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

char str[nsize];
set <string> s;
int main() {
    scanf("%s", str);
    int l = strlen(str);
    for (int i = 0; i < l; i++) {
        s.insert(str+i);
    }
    for (string tmp : s) {
        printf("%d\n", l - tmp.size());
    }
    return 0;
}