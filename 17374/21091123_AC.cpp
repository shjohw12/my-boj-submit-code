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
        int x = abs(coin-bit)/(a+b);
        int res = 0;
        for (int i=0; i<3; i++) {
            int aa = a*(x+"210"[i]-'1'), bb = b*(x+"210"[i]-'1');
            int tbit = bit+(bit<coin?aa:-aa), tcoin = coin+(bit<coin?-bb:bb);
            res = max(res, min(tbit, tcoin));
        }
        printf("%d\n", res);
    }
    return 0;
}