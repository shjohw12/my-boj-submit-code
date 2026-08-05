#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    ll n; scanf("%lld", &n);
    if (n<=2) {
        printf("%s\n", n==1 ? "SK" : "CY");
        return 0;
    }
    n = (n-3)%9;
    if (n==4 || n==6 || n==8) printf("CY");
    else printf("SK");
    return 0;
}