class Solution {
public:
    int surfaceArea(vector<vector<int>>& a) {
        int n = a.size(), m = a[0].size(), ans = 0;
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (a[i][j]) ans += 2;
                if (i==0) ans += a[i][j];
                if (i==n-1) ans += a[i][j];
                if (j==0) ans += a[i][j];
                if (j==m-1) ans += a[i][j];
                if (i+1<n) ans += abs(a[i][j]-a[i+1][j]);
                if (j+1<m) ans += abs(a[i][j]-a[i][j+1]);
            }
        }
        return ans;
    }
};