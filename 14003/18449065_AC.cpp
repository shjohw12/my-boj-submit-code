#include <stdio.h>
#include <vector>
#include <stack>
using namespace std;
#define pii pair <int, int>
#define mp make_pair
#define pb push_back

vector <pii> v[1000001];
int A[1000001];
stack <int> s;
int main()
{
    int n;
    scanf("%d", &n);
    int t;
    scanf(" %d", &t);
    v[1].pb(mp(0, t));
    int maxlen = 1;
    A[1] = t;
    while (--n) {
        scanf(" %d", &t);
        if (t >= A[maxlen]) {
            if (t > A[maxlen]) {
                int idx = v[maxlen].size() - 1;
                v[++maxlen].pb(mp(idx, t));
                A[maxlen] = t;
            }
            continue;
        }
        if (t <= A[1]) {
            if (t < A[1]) {
                v[1].pb(mp(0, t));
                A[1] = t;
            }
            continue;
        }
        int left = 0;
        int right = maxlen;
        while (1) {
            int half = (left + right) / 2;
            int cur = A[half];
            if (cur < t) {
                if (A[half + 1] > t) {
                    int idx = v[half].size() - 1;
                    v[++half].pb(mp(idx, t));
                    A[half] = t;
                    break;
                }
                else if (A[half + 1] < t) left = half;
                else break;
            }
            else if (cur > t) right = half;
            else break;
        }
    }
    int idx = 0;
    for (int i = maxlen; i >= 1; i--) {
        pii p = v[i][idx];
        s.push(p.second);
        idx = p.first;
    }
    printf("%d\n", maxlen);
    while (!s.empty()) {
        printf("%d ", s.top());
        s.pop();
    }
    return 0;
}