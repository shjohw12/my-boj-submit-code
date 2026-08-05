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
        int w = traverse(p.first, cur + p.second);
        if (w > res) res = w;
    }

    A[node] = res;
    return res;
}

int init(int node)
{
    vector <pair <int, int>> v = T[node];
    if (v.empty()) return 0;

    int res;
    pair <int, int> left = v[0];
    int left_val = A[left.first];
    if (left_val) res = left_val;
    else res = traverse(left.first, 0) + left.second;
    if (v.size() == 1) return res;

    pair <int, int> right = v[1];
    int right_val = A[right.first];
    if (right_val) res += right_val;
    else res += traverse(right.first, 0) + right.second;
    return res;
}

int main()
{
    int n;
    scanf("%d", &n);

    while (getchar() != EOF) {
        int t1, t2, w;
        scanf("%d %d %d", &t1, &t2, &w);
        T[t1].push_back(make_pair(t2, w));
    }

    int max = init(1);
    for (int i = 2; i <= n; i++) {
        int tmp = init(i);
        if (tmp > max) max = tmp;
    }

    printf("%d", max);

    return 0;
}