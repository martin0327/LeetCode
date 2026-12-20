class Solution {
public:
    int countSubarrays(vector<int>& a) {
        int ans = 0;
        map<int,int> mp;
        for (auto &x : a) mp[x]++;
        for (auto &[k,v] : mp) {
            ans += v - 1;
        }
        return ans;
    }
};