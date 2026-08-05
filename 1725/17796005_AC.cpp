#include <stdio.h>
#include <stack>
using namespace std;

stack < pair <int, int> > s;
int main()
{
    int n;
    scanf("%d", &n);
    int t;
    scanf(" %d", &t);
    s.push(make_pair(0, 0));
    s.push(make_pair(1, t));
    int res = 0;
    for (int i = 2; i <= n; i++) {
        scanf(" %d", &t);
        pair <int, int> p = s.top();
        int h = p.second;
        int tidx;
        if (t < h) {
            while (t < h) {
                int size = (i - p.first) * h;
                if (size > res) res = size;
                s.pop();
                tidx = p.first;
                p = s.top();
                h = p.second;
            }
            if (t != h) s.push(make_pair(tidx, t));
        }
        else if (t > h) s.push(make_pair(i, t));
    }
    while (!s.empty()) {
        pair <int, int> p = s.top();
        s.pop();
        int size = (n - p.first + 1) * p.second;
        if (size > res) res = size;
    }
    printf("%d", res);
    return 0;
}