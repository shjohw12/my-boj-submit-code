using namespace std;

#include <stdio.h>
#include <map>

map <int, int> T[100001];
int A[100001];
bool visited[100001];

int traverse(int node, int cur)
{
    visited[node] = true;
    map <int, int> m = T[node];
    map <int, int>::iterator iter;
    int res = cur;
    for (iter = m.begin(); iter != m.end(); iter++) {
        pair <int, int> p = *iter;
        if (visited[p.first]) continue;
        T[p.first].erase(node);
        int w = traverse(p.first, cur) + p.second;
        if (w > res) res = w;
    }

    A[node] = res;
    return res;
}

int init(int node)
{
    map <int, int> m = T[node];
    if (m.empty()) return 0;
    map <int, int>::iterator iter = m.begin();
    pair <int, int> p = *iter;
    int t1 = A[p.first] + p.second;
    if (m.size() == 1) {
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
    for (; iter != m.end(); iter++) {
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

	while (getchar() != 26) {
		int p, c, w;
		scanf("%d", &p);
		getchar();
        scanf("%d", &c);
		while (c != -1) {
			getchar();
			scanf("%d", &w);
			getchar();
            T[p].insert(make_pair(c, w));
            T[c].insert(make_pair(p, w));
            scanf("%d", &c);
		}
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