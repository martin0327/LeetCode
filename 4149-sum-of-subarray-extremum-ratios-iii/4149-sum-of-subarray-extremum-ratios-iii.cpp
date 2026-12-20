using ll = long long;
using pii = pair<ll,ll>;
using vp = vector<pii>;
class Solution {
public:
    long long extremumRatioSum(vector<int>& a) {
        ll n = a.size(), ans = 0;
        vp b;
        for (auto &x : a) {
            if (b.empty() || b.back().first != x) {
                b.push_back({x,1});
            }
            else b.back().second++;
        }
        for (auto [x,y] : b) {
            ans += y*(y+1)/2;
        }
        return ans;
    }
};