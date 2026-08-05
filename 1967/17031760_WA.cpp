using namespace std;

#include <stdio.h>
#include <memory.h>
#include <vector>

vector <pair <int, int>> T[10001];
int A[10001];

int traverse(int node, int cur)
{
    vector <pair <int, int>> v = T[node];
    vector <pair <int, int>>::iterator iter;
    int res = cur;
    for (iter = v.begin(); iter != v.end(); iter++) {
        pair <int, int> p = *iter;
        int w = traverse(p.first, cur) + p.second;
        if (w > res) res = w;
    }

    A[node] = res;
    return res;
}

int init(int node)
{
    vector <pair <int, int>> v = T[node];
    if (v.empty()) return 0;

    pair <int, int> left = v[0];
    int res = A[left.first] + left.second;
    if (v.size() == 1) return res;

    pair <int, int> right = v[1];
    res += A[right.first] + right.second;
    return res;
}

int main()
{
    int n;
    scanf("%d", &n);
    if (n == 1) {
        printf("0");
        return 0;
    }

    while (getchar() != EOF) {
        int t1, t2, w;
        scanf("%d %d %d", &t1, &t2, &w);
        T[t1].push_back(make_pair(t2, w));
    }

    traverse(1, 0);
    int max = init(1);
    for (int i = 2; i <= n; i++) {
        int t = init(i);
        if (t > max) max = t;
    }
    printf("%d", max);
    return 0;
}