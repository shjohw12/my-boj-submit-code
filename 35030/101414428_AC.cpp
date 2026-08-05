#include <bits/stdc++.h>
using namespace std;

bool notPrime[100'0001];
int special[100'001];
int psum[100'001];

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    notPrime[0] = notPrime[1] = true;

    for (int i = 2; i <= 100'0000; i++)
    {
        for (long long j = (long long)i * i; j <= 100'0000; j += i)
        {
            notPrime[j] = true;
        }
    }

    for (int i = 1; i <= 100'000; i++)
    {
        if (notPrime[i + 1])
        {
            continue;
        }
        string s = to_string(i);
        int size = s.size();
        bool ok = true;
        for (int i = 1; i < size; i++)
        {
            long long l = (long long)(stoi(s.substr(0, i))) * stoi(s.substr(i, size - i)) + 1;
            if (notPrime[l])
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            special[i] = 1;
        }
    }

    for (int i = 1; i <= 100'000; i++)
    {
        psum[i] = special[i];
        psum[i] += psum[i - 1];
    }

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        cout << psum[n] << '\n';
    }

    return 0;
}