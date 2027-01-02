using vi = vector<int>;
class Solution {
public:
    vector<int> beautifulArray(int n) {
        function<vi(int)> f = [&] (int n) {
            if (n == 1) {
                vi ret = {1};
                return ret;
            }
            int m = n / 2;
            auto a = f(n-m);
            auto b = f(m);
            vi ret;
            for (auto x : a) ret.push_back(2*x-1);
            for (auto x : b) ret.push_back(2*x);
            return ret;
        };
        return f(n);
    }
};