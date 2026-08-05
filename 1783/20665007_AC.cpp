#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    if (n == 1) {
        printf("1");
        return 0;
    }
    if (n == 2) {
        if (m <= 2) printf("1");
        else if (m <= 4) printf("2");
        else if (m <= 6) printf("3");
        else printf("4");
        return 0;
    }
    if (m <= 4) printf("%d", m);
    else if (m == 5) printf("4");
    else printf("%d", m-2);
    return 0;
}