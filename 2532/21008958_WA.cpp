#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef tuple <int, int, int> tp;
const int N = 5e5+5;
const int inf = 1e9+1;

tp A[N*2];
set <tp> s;
int lev[N];
int main() {
    int n;
    scanf("%d", &n);
    for (int i=0; i<n; i++) {
        int num, le, ri;
        scanf("%d%d%d", &num,&le,&ri);
        A[i*2] = {le, -ri, num};
        A[i*2+1] = {ri, le, num};
    }
    sort(A, A+2*n);
    int res = 1;
    for (int i=0; i<2*n; i++) {
        int le, ri, num;
        tie(le, ri, num) = A[i];
        if (ri < 0) {
            ri = -ri;
            auto it = s.lower_bound({ri, -inf, 0});
            if (it == s.end()) lev[num] = 1;
            else {
                int par = get<2>(*it);
                res = max(res, lev[num]=lev[par]+1);
            }
            s.insert({ri, -le, num});
        }
        else {
            s.erase({le, -ri, num});
        }
    }
    printf("%d\n", res);
    return 0;
}