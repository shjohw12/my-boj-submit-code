#include <bits/stdc++.h>
using namespace std;
 
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
 
    string s;
    cin >> s;
    int size = s.size();
 
    string mod4 = s.substr(size - 2);
 
    if ("00" == mod4)
    {
        cout << string(size, '1') << '\n';
    }
    else if ("01" == mod4)
    {
        cout << s << '\n';
    }
    else if ("10" == mod4)
    {
        if (size == 2)
        {
            cout << 0 << '\n';
            return 0;
        }
 
        if (count(s.begin(), s.end(), '1') == size - 1)
        {
            cout << string(size - 2, '1') + "00" << '\n';
        }
        else
        {
            cout << string(size, '1') << '\n';
        }
    }
    else if ("11" == mod4)
    {
        cout << s << '\n';
    }
 
    return 0;
}
