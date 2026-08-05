#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

priority_queue <int> odd;
int main() {
    int n;
    scanf("%d", &n);
    int sum = 0, cnt1 = 0, even = 0;
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        sum += a;
        if (!a) continue;
        if (a == 1) cnt1++;
        else {
            if (a & 1) odd.push(a);
            else even += a;
        }
    }
    if (sum % 3 > 0) {
        printf("NO");
        return 0;
    }
    while (1) {
        if (!cnt1) {
            printf("YES");
            return 0;
        }
        if (even) {
            cnt1--;
            even -= 2;
        }
        else if (odd.size()) {
            cnt1--;
            int cur = odd.top();
            odd.pop();
            if (cur == 3) cnt1++;
            else odd.push(cur-2);
        }
        else {
            printf("NO");
            return 0;
        }
    }
    return 0;
}