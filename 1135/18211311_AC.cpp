#include <stdio.h>
#include <algorithm>
#include <vector>
using namespace std;

#define MAX(a, b) ( ((a) > (b)) ? (a) : (b) )

vector <int> v[50];

bool cmp(const int &a, const int &b) {
    return a > b;
}

int f(int node)
{
    vector <int> vv = v[node];
    int vsize = vv.size();
    if (vsize == 0) return 0;
    vector <int> tv;
    for (int i = 0; i < vsize; i++) {
        tv.push_back(f(vv[i]));
    }
    sort(tv.begin(), tv.end(), cmp);
    for (int i = 0; i < vsize; i++) {
        tv[i] += i;
    }
    sort(tv.begin(), tv.end(), cmp);
    return MAX(tv.front()+1, vsize);
}

int main()
{
    int n;
    scanf("%d ", &n);
    getchar();
    getchar();
    for (int i = 1; i < n; i++) {
        int t;
        scanf(" %d", &t);
        v[t].push_back(i);
    }
    printf("%d", f(0));
    return 0;
}