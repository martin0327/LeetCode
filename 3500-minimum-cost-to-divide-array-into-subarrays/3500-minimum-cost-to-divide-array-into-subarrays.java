class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        long[] N = new long[n + 1], S = new long[n + 1], dp = new long[n + 1];
        for (int i = 0; i < n; i++)
            N[i + 1] = N[i] + nums[i];  // N[i] = sum(nums[:i])
        for (int i = n - 1; i >= 0; i--)
            S[i] = S[i + 1] + cost[i];  // S[i] = sum(cost[i:])

        for (int j = 1; j <= n; j++) {
            dp[j] = Long.MAX_VALUE;
            for (int i = 0; i < j; i++)
                dp[j] = Math.min(dp[j], dp[i] + (N[j] - N[i] + k) * S[i]);
        }

        return dp[n];
    }
}