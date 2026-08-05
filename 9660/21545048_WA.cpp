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
    n = (n-1)%9;
    if (n==1||n==6||n==8) printf("CY");
    else printf("SK");
    return 0;
}