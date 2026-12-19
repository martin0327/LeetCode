class Solution {
public:
    bool isPrefixString(string s, vector<string>& a) {
        int n = s.size(), m = a.size();
        for (int i=0,j=0; i<n&&j<m; j++) {
            for (auto &x : a[j]) {
                if (i >= n || x != s[i]) return false;
                i++;
            }
            if (i == n) return true;
        }
        return false;
    }
};