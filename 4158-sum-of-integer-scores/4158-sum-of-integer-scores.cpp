using vi = vector<int>;
class Solution {
public:
    int scoresSum(vector<int>& a) {
        int ans = 0;
        vi cnt;
        for (auto x : a) {
            auto s = to_string(x);
            cnt.assign(10,0);
            for (auto ch : s) {
                cnt[ch-'0']++;
            }
            for (int i=0; i<10; i++) {
                if (cnt[i] > 1) ans += cnt[i] * i;
            }
        }
        return ans;
    }
};