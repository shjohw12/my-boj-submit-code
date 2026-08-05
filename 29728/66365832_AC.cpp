#include<bits/stdc++.h>
using namespace std;

bool notPrime[5005005];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    for (int i = 4; i < 5005005; i += 2) {
        notPrime[i] = true;
    }

    for (int i = 3; i < 5005005; i += 2) {
        if (notPrime[i]) {
            continue;
        }
        if ((long long)(i)*i >= 5005005) {
            continue;
        }
        for (int j = i * i; j < 5005005; j += i * 2) {
            notPrime[j] = true;
        }
    }

    int N; cin >> N;

    char front = 'B';
    char back = 'B';

    int b = 1;
    int s = 0;

    for (int i = 2; i <= N; i++) {
        if (notPrime[i]) {
            ++b;
            back = 'B';
        }
        else {
            if (back == 'B') {
                --b;
                s += 2;
                back = 'S';
                if (b == 0) {
                    front = 'S';
                }
            }
            else {
                ++s;
                back = 'S';
            }
            swap(front, back);
        }
    }

    cout << b << ' ' << s << '\n';




    return 0;
}