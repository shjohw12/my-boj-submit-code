#include <stdio.h>
#include <memory.h>
#include <list>
using namespace std;

#define check(num, l) { \
    for (int i = 0; i < num - 1; i++) { \
        list<int>::iterator iter = l.begin(); \
        int first = *(iter++); \
        bool connect = false; \
        for (; iter != l.end(); iter++) { \
            if (T[first][*iter]) { \
                connect = true; \
                list <int>::iterator iter2 = l.begin(); \
                iter2++; \
                for (; iter2 != l.end(); iter2++) { \
                    if (T[*iter][*iter2]) T[first][*iter2] = true; \
                } \
                l.erase(iter); \
                break; \
            } \
        } \
        if (!connect) return false; \
    } \
}

bool G[11][11];
bool T[11][11];
int P[11];
list <int> l1;
list <int> l2;
bool visited[11];
int n;
unsigned res = -1;

bool connected(int idx)
{
    for (int i = 1; i <= n; i++) {
        if (visited[i]) l1.push_back(i);
        else l2.push_back(i);
    }
    check(idx, l1);
    check(n - idx, l2);

    return true;
}

void comb(int idx, int cnt, int lim, bool even)
{
    if (cnt > lim) {
        l1.clear();
        l2.clear();
        memcpy(T, G, sizeof(G));
        int p1 = 0, p2 = 0;
        for (int i = 1; i <= n; i++) {
            if (visited[i]) p1 += P[i];
            else p2 += P[i];
        }
        int dif = (p1 > p2) ? (p1 - p2) : (p2 - p1);
        bool con;
        if (even) con = connected(lim + 1);
        else con = connected(lim);
        if ((con) && (dif < res)) res = dif;
        return;
    }

    for (int i = idx; i <= n - lim + cnt; i++) {
        visited[i] = true;
        comb(i + 1, cnt + 1, lim, even);
        visited[i] = false;
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        getchar();
        scanf("%d", P + i);
    }
    for (int i = 1; i <= n; i++) {
        getchar();
        bool *p = G[i];
        int cnt;
        scanf("%d", &cnt);
        for (int j = 0; j < cnt; j++) {
            getchar();
            int t;
            scanf("%d", &t);
            p[t] = true;
        }
    }
    int l = (n % 2) ? (n / 2) : (n / 2) - 1;
    for (int i = 1; i <= l; i++) {
        comb(1, 1, i, false);
        memset(visited, false, sizeof(visited));
    }
    if (n % 2 == 0) {
        visited[1] = true;
        comb(2, 1, l, true);
    }
    printf("%d", res);

    return 0;
}