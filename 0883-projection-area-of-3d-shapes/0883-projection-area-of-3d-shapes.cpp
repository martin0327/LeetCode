class Solution {
public:
    int projectionArea(vector<vector<int>>& a) {
        int n = a.size(), ans = 0;
        for (int i=0; i<n; i++) {
            int mx = 0;
            for (int j=0; j<n; j++) {
                if (a[i][j]) ans++;
                mx = max(mx, a[i][j]);
            }
            ans += mx;
        }
        for (int j=0; j<n; j++) {
            int mx = 0;
            for (int i=0; i<n; i++) {
                mx = max(mx, a[i][j]);
            }
            ans += mx;
        }
        return ans;
    }
};