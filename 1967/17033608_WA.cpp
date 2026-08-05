using namespace std;

#include <stdio.h>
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
    vector <pair <int, int>>::iterator iter = v.begin();
    pair <int, int> p = *iter;
    int t1 = A[p.first] + p.second;
    if (v.size() == 1) {
        return t1;
    }
    int tmp;
    iter++;
    p = *iter;
    int t2 = A[p.first] + p.second;
    if (t1 < t2) {
       tmp = t1;
       t1 = t2;
       t2 = tmp;
    }
    iter++;
    for (; iter != v.end(); iter++) {
        p = *iter;
        tmp = A[p.first] + p.second;
        if (tmp > t1) {
            t2 = t1;
            t1 = tmp;
            continue;
        }
        if (tmp > t2) {
            t2 = tmp;
        }
    }

    return t1 + t2;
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