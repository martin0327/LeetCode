class Solution {
public:
    int surfaceArea(vector<vector<int>>& a) {
        int n = a.size(), m = a[0].size(), ans = 0;
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                ans += a[i][j]?2:0;
                ans += a[i][j] * ((!i)+(i==n-1)+(!j)+(j==m-1));
                if (i+1<n) ans += abs(a[i][j]-a[i+1][j]);
                if (j+1<m) ans += abs(a[i][j]-a[i][j+1]);
            }
        }
        return ans;
    }
};