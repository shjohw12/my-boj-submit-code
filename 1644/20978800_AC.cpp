#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 4e6+5;

bitset<N> notPrime;
vector <int> prime;
int main() {
    int n;
    scanf("%d", &n);
    prime.pb(2);
    for (int i=4; i<N; i+=2) notPrime[i] = true;
    for (ll i=3; i<N; i+=2) {
        if (notPrime[i]) continue;
        prime.pb(i);
        for (ll j=i*i; j<N; j+=i*2) notPrime[j] = true;
    }
    int le = 0, ri = 0, sum = 2, res = 0;
    while (ri < prime.size()) {
        if (sum == n) {
            res++;
            sum += prime[++ri];
        }
        else if (sum < n) sum += prime[++ri];
        else sum -= prime[le++];
    }
    printf("%d\n", res);
    return 0;
}