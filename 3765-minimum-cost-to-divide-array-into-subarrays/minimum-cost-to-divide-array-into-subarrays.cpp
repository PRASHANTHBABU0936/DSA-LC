class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> P(n + 1, 0), C(n + 1, 0);
        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        for (int i = n - 1; i >= 0; i--) {
            long long kTerm = (long long)k * (C[n] - C[i]);
            for (int j = i + 1; j <= n; j++) {
                long long cur = dp[j] + P[j] * (C[j] - C[i]) + kTerm;
                dp[i] = min(dp[i], cur);
            }
        }
        return dp[0];
    }
};