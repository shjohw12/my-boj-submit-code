#include <stdio.h>
#include <string>
#include <map>
using namespace std;

map <string, int> M;
int set[200001];
int elem[200001];
int ran[200001];

int find(int node)
{
    if (set[node] == node) return node;
    return set[node] = find(set[node]);
}

void unite(int n1, int n2)
{
    n1 = find(n1);
    n2 = find(n2);
    if (n1 != n2) {
        if (ran[n1] < ran[n2]) {
            set[n1] = n2;
            elem[n2] += elem[n1];
            printf("%d\n", elem[n2]);
        }
        else {
            set[n2] = n1;
            if (ran[n1] == ran[n2]) ran[n1]++;
            elem[n1] += elem[n2];
            printf("%d\n", elem[n1]);
        }
    }
    else printf("%d\n", elem[n1]);
}

int main()
{
    int TC;
    scanf("%d", &TC);
    while (TC--) {
        int F;
        scanf(" %d", &F);
        for (int i = 1; i <= 2*F; i++) {
            set[i] = i;
            elem[i] = 1;
            ran[i] = 0;
        }
        M.clear();
        int idx = 0;
        while (F--) {
            char a[21];
            char b[21];
            scanf(" %s %s", a, b);
            string s1 = a, s2 = b;
            int n1, n2;
            map <string, int>::iterator iter;
            if ( (iter = M.find(s1)) == M.end() ) M.insert(make_pair(s1, n1=(++idx)));
            else n1 = (*iter).second;
            if ( (iter = M.find(s2)) == M.end() ) M.insert(make_pair(s2, n2=(++idx)));
            else n2 = (*iter).second;
            unite(n1, n2);
        }
    }
    return 0;
}