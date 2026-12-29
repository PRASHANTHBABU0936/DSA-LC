class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n), dp(1 << n, -1);
        for (auto& e : edges) pre[e[1]] |= 1 << e[0];
        dp[0] = 0;
        for (int m = 0; m < (1 << n); m++) {
            if (dp[m] < 0) continue;
            int p = __builtin_popcount(m) + 1;
            for (int r = ((1 << n) - 1) ^ m; r; r &= r - 1) {
                int i = __builtin_ctz(r);
                if ((pre[i] & m) != pre[i]) continue;
                int nm = m | (1 << i);
                dp[nm] = max(dp[nm], dp[m] + p * score[i]);
            }
        }
        return dp.back();
    }
};