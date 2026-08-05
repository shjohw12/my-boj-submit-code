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
            if (x < A[*iter].x) break;
        }
        xl.insert(iter, i);
        for (iter = yl.begin(); iter != yl.end(); iter++) {
            if (y < A[*iter].y) break;
        }
        yl.insert(iter, i);
        for (iter = cl.begin(); iter != cl.end(); iter++) {
            if (cost < A[*iter].cost) break;
        }
        cl.insert(iter, i);
        mydata d;
        d.x = x; d.y= y; d.cost = cost;
        A[i] = d;
    }
    list <int>::iterator iter;
    int rem = (A[xl.back()].x - A[xl.front()].x + A[yl.back()].y - A[yl.front()].y) * 2;
    int cur = 0;
    int res = 0;
    while (rem > cur) {
        list <int>::iterator iter;
        list <int>::reverse_iterator riter;
        iter = xl.begin();
        int xbegin = -A[*iter].x;
        iter++;
        xbegin += A[*iter].x;
        xbegin *= 2;
        riter = xl.rbegin();
        int xend = A[*riter].x;
        riter++;
        xend -= A[*riter].x;
        xend *= 2;
        iter = yl.begin();
        int ybegin = -A[*iter].y;
        iter++;
        ybegin += A[*iter].y;
        ybegin *= 2;
        riter = yl.rbegin();
        int yend = A[*riter].y;
        riter++;
        yend -= A[*riter].y;
        yend *= 2;
        int cost = A[cl.back()].cost;
        int cut;
        int sw = max(xbegin, xend, ybegin, yend, cost);
        switch (sw) {
            case 1:
                cut = xl.front();
                xl.pop_front();
                lierase(yl);
                lierase(cl);
                rem -= xbegin;
                break;
            case 2:
                cut = xl.back();
                xl.pop_back();
                lierase(yl);
                lierase(cl);
                rem -= xend;
                break;
            case 3:
                cut = yl.front();
                yl.pop_front();
                lierase(xl);
                lierase(cl);
                rem -= ybegin;
                break;
            case 4:
                cut = yl.back();
                yl.pop_back();
                lierase(xl);
                lierase(cl);
                rem -= yend;
                break;
            case 5:
                cut = cl.back();
                cl.pop_back();
                lierase(xl);
                lierase(yl);
                break;
        }
        cur += A[cut].cost;
        res++;
    }

    printf("%d", res);
    return 0;
}