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
    printf("%s\n", (n%4) ? "SK" : "CY");
    return 0;
}