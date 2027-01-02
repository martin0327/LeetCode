using vi = vector<int>;
const int sz = 10;
class Solution {
public:
    int scoresSum(vector<int>& a) {
        int ans = 0;
        vi cnt;
        for (auto x : a) {
            auto s = to_string(x);
            cnt.assign(sz,0);
            for (auto ch : s) {
                cnt[ch-'0']++;
            }
            for (int i=0; i<sz; i++) {
                if (cnt[i] > 1) ans += cnt[i] * i;
            }
        }
        return ans;
    }
};