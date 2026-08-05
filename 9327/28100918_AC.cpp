#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
const int IMPOSSIBLE = 1000000001;
 
// sum[i]: 구간 [i, N)까지의 세트 용량 합
int N, S[100], sum[100], dp[101][200001];
 
int convert(int pos, int remain){
    // 더 이상 세트가 남지 않았을 경우 무조건 불가능
    if(pos == N) return IMPOSSIBLE;
 
    int &ret = dp[pos][remain];
    if(ret != -1) return ret;
    // 불가능한 경우
    if(sum[pos]*2 < remain) return ret = IMPOSSIBLE;
 
    // 이번 세트는 변환하지 않는 경우
    ret = convert(pos+1, remain);
    // 이번 세트를 변환할 경우
    // i) 변환했더니 remain 이상인 경우: 불필요한 확보용량을 리턴
    if(S[pos]*2 >= remain) ret = min(ret, S[pos]*2-remain);
    // ii) 그렇지 않은 경우: 다음 세트로 넘어감
    else ret = min(ret, convert(pos+1, remain-S[pos]*2));
    
    return ret;
}
 
int main(){
    int T;
    scanf("%d", &T);
    for(int t=0; t<T; t++){
        int E;
        scanf("%d %d", &N, &E);
        for(int i=0; i<N; i++)
            scanf("%d", S+i);
        // sum 배열 값 구하기
        sum[N-1] = S[N-1];
        for(int i=N-2; i>=0; i--)
            sum[i] = sum[i+1] + S[i];
 
        memset(dp, -1, sizeof(dp));
        // 절대 확보할 수 없을 경우
        if(E > sum[0]*2) puts("FULL");
        // e=0일 경우 무조건 답은 0
        else if(E == 0) puts("0");
        // 그 외 일반적인 경우: dp로 답 구함
        else printf("%d\n", (convert(0, E)+E)/2);
    }
}