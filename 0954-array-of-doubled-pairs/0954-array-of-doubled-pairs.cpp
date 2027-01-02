using vi = vector<int>;
const int sz = 1e5+1;
class Solution {
public:
    bool canReorderDoubled(vector<int>& a) {
        int n = a.size(), z = 0;
        vi pos(sz), neg(sz);
        for (auto &x : a) {
            if (x == 0) z++;
            if (x > 0) pos[x]++;
            if (x < 0) neg[-x]++;
        }
        if (z&1) return false;
        auto f = [&] (vi a) {
            for (int i=1; i<sz; i++) {
                if (a[i] > 0) {
                    if (2*i < sz && a[i] <= a[2*i]) {
                        a[2*i] -= a[i];
                    }
                    else return false;
                }
            }
            return true;
        };
        if (!f(pos)) return false;
        if (!f(neg)) return false;
        return true;
    }
};