class Solution {
public:
    long long maxProduct(vector<int>& a) {
        for (auto &x : a) x = abs(x);
        sort(a.rbegin(), a.rend());
        auto ans = (long long) a[0] * a[1] * 1e5;
        return ans;
    }
};