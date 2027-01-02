using vi = vector<int>;
const int inf = 2e9;
class Solution {
public:
    int minAreaRect(vector<vector<int>>& a) {
        int n = a.size(), ans = inf;
        set<vi> s(a.begin(), a.end());
        for (int i=0; i<n; i++) {
            for (int j=i+1; j<n; j++) {
                auto &x = a[i], &y = a[j];
                if (x[0] == y[0] || x[1] == y[1]) continue;
                vi t = {x[0],y[1]};
                vi u = {y[0],x[1]};
                if (s.count(t) && s.count(u)) {
                    int xd = abs(x[0]-y[0]);
                    int yd = abs(x[1]-y[1]);
                    ans = min(ans, xd*yd);
                }
            }
        }
        if (ans == inf) ans = 0;
        return ans;
    }
};