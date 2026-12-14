class Solution {
public:
    int countPyramids(vector<vector<int>>& a) {
        int n = a.size(), m = a[0].size();
        auto pre = a, suf = a;
        for (int i=0; i<n; i++) {
            for (int j=1; j<m; j++) {
                if (a[i][j]) pre[i][j] += pre[i][j-1];
            }
            for (int j=m-2; j>=0; j--) {
                if (a[i][j]) suf[i][j] += suf[i][j+1];
            }
        }
        int ans = 0;
        vector<int> dp(m);
        auto f = [&] (int i, int j) {
            if (!a[i][j]) dp[j] = 0;
            else {
                auto l = pre[i][j];
                auto r = suf[i][j];
                int t = min(min(l,r)-1, dp[j]);
                ans += t;
                dp[j] = t + 1;
            }
        };
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                f(i,j);
            }
        }
        dp.assign(m,0);
        for (int i=n-1; i>=0; i--) {
            for (int j=0; j<m; j++) {
                f(i,j);
            }
        }
        return ans;
    }
};