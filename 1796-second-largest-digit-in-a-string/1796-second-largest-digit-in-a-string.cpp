class Solution {
public:
    int secondHighest(string s) {
        vector<int> cnt(10);
        for (auto &ch : s) {
            if ('0' <= ch && ch <= '9') cnt[ch-'0']++;
        }
        for (int i=9,flag=0; i>=0; i--) {
            if (cnt[i]) {
                if (flag) return i;
                else flag = true;
            }
        }
        return -1;
    }
};