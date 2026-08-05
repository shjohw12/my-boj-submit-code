#include <iostream>
using namespace std;

int main(){

    ios::sync_with_stdio(0); cin.tie(0);

    // printf scanf
    // endl ->

    int a, b;
    cin >> a >> b ;
    int num[100100];
    int sum[100100];
    sum[0] = 0;

    for(int i=0; i<a; i++){
        cin >> num[i];
    }

    for(int i=1; i<=a; i++){
        sum[i] = sum[i-1] + num[i-1];
    }

    for(int k=0; k<b; k++){
        int i, j;
        cin >> i >> j;
        cout << sum[j] - sum[i-1] << '\n';
    }

    return 0;

}