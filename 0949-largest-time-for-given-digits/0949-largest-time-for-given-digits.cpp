using pii = pair<int,int>;
class Solution {
public:
    string largestTimeFromDigits(vector<int>& a) {
        sort(a.begin(), a.end());
        pii res = {-1,-1};
        do {
            int x = 10*a[0] + a[1];
            int y = 10*a[2] + a[3];
            if (0 <= x && x < 24) {
                if (0 <= y && y < 60) {
                    pii t = {x,y};
                    res = max(res, t);
                }   
            }
        } while(next_permutation(a.begin(), a.end()));
        string ans;
        if (res.first == -1) ans = "";
        else {
            auto [x,y] = res;
            auto s = to_string(x);
            auto t = to_string(y);
            while (s.size() < 2) s = "0" + s;
            while (t.size() < 2) t = "0" + t;
            ans = s + ":" + t;
        }
        return ans;
    }
};