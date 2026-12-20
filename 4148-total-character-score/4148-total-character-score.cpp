class Solution {
public:
    int calculateScore(string s, string cs, vector<int>& ls) {
        int n = cs.size(), sz = 26, ans = 0;
        vector<int> cnt(sz), lim(sz);
        for (int i=0; i<n; i++) {
            lim[cs[i]-'a'] = ls[i];
        }
        for (auto ch : s) cnt[ch-'a']++;
        for (int i=0; i<sz; i++) {
            ans += min(cnt[i],lim[i]);
        }
        return ans;
    }
};