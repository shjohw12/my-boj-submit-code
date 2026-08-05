#include <stdio.h>
#include <stack>
using namespace std;
#define SIZE 500000
#define mp make_pair
typedef long long ll;
typedef pair <ll, int> pli;

stack <pli> s;
int main()
{
    int n;
    scanf("%d", &n);
    int res = n-1;
    ll t;
    scanf(" %lld", &t);
    s.push(mp(t, 0));
    for (int i = 1; i < n; i++) {
        scanf(" %lld", &t);
        pli p = s.top();
        while (p.first < t) {
            s.pop();
            if (i - p.second > 1) res += i - p.second - 1;
            if (s.empty()) break;
            p = s.top();
        }
        s.push(mp(t, i));
    }
    printf("%d", res);
    return 0;
}