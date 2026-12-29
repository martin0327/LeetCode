class Solution {
public:
    bool isLongPressedName(string s, string t) {
        auto f = [&] (string s) {
            vector<pair<char,int>> a;
            for (auto ch : s) {
                if (a.empty() || a.back().first != ch) a.push_back({ch,1});
                else a.back().second++;
            }
            return a;
        };
        auto a = f(s), b = f(t);
        int sz = a.size();
        if (sz != b.size()) return false;
        for (int i=0; i<sz; i++) {
            auto [x,y] = a[i];
            auto [z,w] = b[i];
            if (x != z) return false;
            if (y > w) return false;
        }
        return true;
    }
};