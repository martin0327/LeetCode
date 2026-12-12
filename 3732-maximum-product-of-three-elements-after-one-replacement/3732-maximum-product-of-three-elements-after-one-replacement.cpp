class Solution {
public:
    long long maxProduct(vector<int>& a) {
        for (auto &x : a) x = abs(x);
        sort(a.rbegin(), a.rend());
        long long ans = a[0];
        ans *= a[1];
        ans *= 1e5;
        return ans;
    }
};