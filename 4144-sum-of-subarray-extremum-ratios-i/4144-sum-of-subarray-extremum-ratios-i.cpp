class Solution {
public:
    double extremumRatioSum(vector<int>& a) {
        int n = a.size();
        double ans = 0;
        for (int i=0; i<n; i++) {
            double mx = a[i], mn = a[i];
            for (int j=i; j<n; j++) {
                mx = max(mx, (double) a[j]);
                mn = min(mn, (double) a[j]);
                ans += mx / mn;
            }
        }
        return ans;
    }
};