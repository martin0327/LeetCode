class Solution {
public:
    int numUniqueEmails(vector<string>& a) {
        auto f = [&] (string &s) {
            int n = s.size(), idx = -1;
            for (int i=0; i<n; i++) {
                if (s[i] == '@') {
                    idx = i;
                    break;
                }
            }
            string ret;
            for (int i=0; i<idx; i++) {
                if (s[i] == '.') continue;
                if (s[i] == '+') break;
                ret += s[i];
            }
            ret += '@';
            for (int i=idx+1; i<n; i++) {
                ret += s[i];
            }
            return ret;
        };
        set<string> ss;
        for (auto &s : a) ss.insert(f(s));
        auto ans = ss.size();
        return ans;
    }
};