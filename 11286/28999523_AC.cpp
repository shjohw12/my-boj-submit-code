#include<bits/stdc++.h>
using namespace std;

int main() {
    int n; scanf("%d",&n);
    // 양수만
    priority_queue<int, vector<int>, greater<int>> minheap;
    // 음수만
    priority_queue<int> maxheap;
    while (n--) {
        int a; scanf("%d", &a);
        if (a != 0) {
            if (a > 0) minheap.push(a);
            else maxheap.push(a);
        }
        else {
            if (minheap.size() == 0) {
                if (maxheap.size() == 0) {
                    printf("0\n");
                }
                else {
                    int b = maxheap.top(); maxheap.pop();
                    printf("%d\n", b);
                }
            }
            else if (maxheap.size() == 0) {
                int b = minheap.top(); minheap.pop();
                printf("%d\n", b);
            }
            else {
                int b = minheap.top();
                // c < 0
                int c = maxheap.top();
                if (b == -c) {
                    printf("%d\n", c);
                    maxheap.pop();
                }
                else if (b < -c) {
                    printf("%d\n", b);
                    minheap.pop();
                }
                else {
                    printf("%d\n", c);
                    maxheap.pop();
                }
            }
        }
    }
    return 0;
}