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
    int TC;
    scanf("%d", &TC);
    for (int tc=1; tc<=TC; tc++) {
        int bit,q,a,b,c,d;
        scanf("%d%d%d%d%d%d", &bit,&q,&a,&b,&c,&d);
        int coin = q/c*d;
        if (bit == coin) {
            printf("%d\n", coin);
            continue;
        }
        while (1) {
            int nextbit = bit+(bit<coin ? a : -a), nextcoin = coin+(bit<coin ? -b : b);
            if (min(nextbit, nextcoin) <= min(bit, coin)) break;
            bit = nextbit, coin = nextcoin;
        }
        printf("%d\n", min(bit, coin));
    }
    return 0;
}