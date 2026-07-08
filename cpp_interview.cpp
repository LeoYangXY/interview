#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numSquares(int n) {
        if(n==1){
            return 1;
        }
        vector<int> dp(n+1);

        dp[0]=0;
        dp[1]=1;

        for(int i=2;i<=n;++i){
            int j=1;
            while(j*j<=n){
                dp[i]=min(dp[i],dp[i-j*j]+1);
            }
        }

        return dp[n];

    }
};

int main() {
    Solution s;
    int n = 12;
    cout << "numSquares(" << n << ") = " << s.numSquares(n) << endl;
    return 0;
}
