#include <stdio.h>
#include <iostream>
#include <stack>
#include <string.h>

#define prt_all(s)  \
{   \
    while (!s.empty()) {    \
        printf("%c", s.top());   \
        s.pop();    \
    }   \
}

using namespace std;

char a[100001];
stack<char> s;

int main()
{
    cin.getline(a, sizeof(a));
    int l = strlen(a);

    int tf = 0;
    for (int i = 0; i < l; i++) {
        char c = a[i];
        if (tf) {
            if (c == '>') tf = 0;
            printf("%c", c);
        }

        else {
            if (c == '<') {
                tf = 1;
                prt_all(s);
                printf("%c", '<');
            }
            else if (c == ' ') {
                prt_all(s);
                printf("%c", ' ');
            }
            else {
                s.push(c);
            }
        }
    }

    prt_all(s);

    return 0;
}