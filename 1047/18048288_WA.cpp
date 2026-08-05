#include <stdio.h>
#include <list>
using namespace std;

#define lierase(l) \
{ \
    for (iter = l.begin(); iter != l.end(); iter++) { \
        if (*iter == cut) { \
            l.erase(iter); \
            break; \
        } \
    } \
}

struct mydata {
    int x, y, cost;
};

list <int> xl;
list <int> yl;
list <int> cl;
mydata A[41];

int max(int xbegin, int xend, int ybegin, int yend, int cost)
{
    int maxvalue = xbegin;
    int maxidx = 1;
    if (xend > maxvalue) {
        maxvalue = xend;
        maxidx = 2;
    }
    if (ybegin > maxvalue) {
        maxvalue = ybegin;
        maxidx = 3;
    }
    if (yend > maxvalue) {
        maxvalue = yend;
        maxidx = 4;
    }
    if (cost > maxvalue) {
        maxidx = 5;
    }
    return maxidx;
}

int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int x, y, cost;
        scanf(" %d %d %d", &x, &y, &cost);
        list <int> :: iterator iter;
        for (iter = xl.begin(); iter != xl.end(); iter++) {
            if (x < *iter) break;
        }
        xl.insert(iter, i);
        for (iter = yl.begin(); iter != yl.end(); iter++) {
            if (y < *iter) break;
        }
        yl.insert(iter, i);
        for (iter = cl.begin(); iter != cl.end(); iter++) {
            if (cost < *iter) break;
        }
        cl.insert(iter, i);
        mydata d;
        d.x = x; d.y= y; d.cost = cost;
        A[i] = d;
    }
    int rem = (*(xl.end()) - *(xl.begin()) + *(yl.end()) - *(yl.begin())) * 2;
    int cur = 0;
    int res = 0;
    while (rem > cur) {
        list <int>::iterator iter;
        iter = xl.begin();
        int xbegin = -A[*iter].x;
        iter++;
        xbegin += A[*iter].x;
        xbegin *= 2;
        iter = xl.end();
        int xend = A[*iter].x;
        iter--;
        xend -= A[*iter].x;
        xend *= 2;
        iter = yl.begin();
        int ybegin = -A[*iter].y;
        iter++;
        ybegin += A[*iter].y;
        ybegin *= 2;
        iter = yl.end();
        int yend = A[*iter].y;
        iter--;
        yend -= A[*iter].y;
        yend *= 2;
        iter = cl.end();
        int cost = A[*iter].cost;
        int cut;
        int sw = max(xbegin, xend, ybegin, yend, cost);
        switch (sw) {
            case 1:
                cut = *(xl.begin());
                xl.pop_front();
                break;
            case 2:
                cut = *(xl.end());
                xl.pop_back();
                break;
            case 3:
                cut = *(yl.begin());
                yl.pop_front();
                break;
            case 4:
                cut = *(yl.end());
                yl.pop_back();
                break;
            case 5:
                cut = *(cl.end());
                cl.pop_back();
                break;
        }
        if (sw <= 2) {
            lierase(yl);
            lierase(cl);
            rem -= cut;
        }
        else if (sw <= 4) {
            lierase(xl);
            lierase(cl);
            rem -= cut;
        }
        else {
            lierase(xl);
            lierase(yl);
            cur += cost;
        }
        res++;
    }

    printf("%d", res);
    return 0;
}