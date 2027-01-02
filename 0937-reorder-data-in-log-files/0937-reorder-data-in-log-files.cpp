vector<string> split_str(string s, const char delim = ' ') {
    vector<string> ret;
    stringstream ss(s);
    string t;
    while (getline(ss, t, delim)) {
        ret.push_back(t);
    }
    return ret;
}
class Solution {
public:
    vector<string> reorderLogFiles(vector<string>& a) {
        vector<pair<string,string>> let;
        vector<string> dig;
        for (auto &s : a) {
            auto t = split_str(s);
            auto ch = t[1][0];
            if ('a' <= ch && ch <= 'z') {
                string u;
                for (int i=1; i<t.size(); i++) {
                    u += t[i] + " ";
                }
                let.push_back({u,s});
            }
            else dig.push_back(s);
        }
        sort(let.begin(), let.end());
        vector<string> ans;
        for (auto &[u,s] : let) ans.push_back(s);
        for (auto &s : dig) ans.push_back(s);
        return ans;
    }
};