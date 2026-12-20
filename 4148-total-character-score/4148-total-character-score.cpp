class Solution {
public:
    int calculateScore(string s, string cs, vector<int>& ls) {
        int n = cs.size();
        map<char,int> cnt,lim;
        for (int i=0; i<n; i++) {
            lim[cs[i]] = ls[i];
        }
        for (auto ch : s) cnt[ch]++;
        int ans = 0;
        for (auto &[k,v] : cnt) {
            ans += min(v, lim[k]);
        }
        return ans;
    }
};