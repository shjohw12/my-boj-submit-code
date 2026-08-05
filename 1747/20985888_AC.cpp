#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e7+5;

bitset<N> notPrime;
vector <int> palprime;
int main() {
    palprime.pb(2);
    for (int i=4; i<N; i+=2) notPrime[i] = true;
    for (ll i=3; i<N; i+=2) {
        if (notPrime[i]) continue;
        string tmp = to_string(i);
        string rev = tmp;
        reverse(rev.begin(), rev.end());
        if (tmp == rev) palprime.pb(i);
        for (ll j=i*i; j<N; j+=i*2) notPrime[j] = true;
    }
    int n;
    scanf("%d", &n);
    printf("%d\n", palprime[lower_bound(palprime.begin(), palprime.end(), n) - palprime.begin()]);
    return 0;
}