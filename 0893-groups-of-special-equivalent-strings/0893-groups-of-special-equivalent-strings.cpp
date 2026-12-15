class Solution {
public:
    int numSpecialEquivGroups(vector<string>& a) {
        set<string> ss;
        for (auto &s : a) {
            int n = s.size();
            string t,u;
            for (int i=0; i<n; i+=2) t += s[i];
            for (int i=1; i<n; i+=2) u += s[i];
            sort(t.begin(),t.end());
            sort(u.begin(),u.end());
            ss.insert(t+u);
        }
        int ans = ss.size();
        return ans;
    }
};