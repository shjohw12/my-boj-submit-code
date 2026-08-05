#include <stdio.h>
#include <stack>
#include <vector>
using namespace std;
#define SIZE 500000
#define mp make_pair
typedef long long ll;
typedef pair <ll, int> pli;
typedef pair <int, int> pii;

ll A[SIZE];
stack <pli> s;
vector <pii> v1;
vector <pii> v2;
int main()
{
    int n;
    scanf("%d", &n);
    ll res = (n*(n-1))/2;
    ll t;
    scanf(" %lld", &t);
    A[0] = t;
    s.push(mp(t, 0));
    for (int i = 1; i < n; i++) {
        scanf(" %lld", &t);
        A[i] = t;
        pli p = s.top();
        while (p.first < t) {
            s.pop();
            res -= n-1-i;
            v1.push_back(mp(p.second, i+1));
            if (s.empty()) break;
            p = s.top();
        }
        s.push(mp(t, i));
    }
    while (!s.empty()) s.pop();
    s.push(mp(A[n-1], n-1));
    for (int i = n-2; i >= 0; i--) {
        t = A[i];
        pli p = s.top();
        while (p.first < t) {
            s.pop();
            res -= i;
            v2.push_back(mp(i-1, p.second));
            if (s.empty()) break;
            p = s.top();
        }
        s.push(mp(t, i));
    }
    vector <pii>::iterator iter1;
    for (iter1 = v1.begin(); iter1 != v1.end(); iter1++) {
        int a = iter1 -> first;
        int b = iter1 -> second;
        vector <pii>::iterator iter2;
        for (iter2 = v2.begin(); iter2 != v2.end(); iter2++) {
            int c = iter2 -> first;
            int d = iter2 -> second;
            if ((a <= c) && (b <= d)) res++;
        }
    }
    printf("%lld", res);
    return 0;
}