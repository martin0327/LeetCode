using pii = pair<int,int>;
class Solution {
public:
    vector<int> diStringMatch(string s) {
        int n = s.size()+1;
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        vector<pii> b;
        for (int i=0; i+1<n; i++) {
            if (s[i] == 'D') {
                if (b.empty() || i > b.back().second+1) b.push_back({i,i});
                else b.back().second = i;
            }  
        }
        for (auto [l,r] : b) {
            // cout << l << " " << r << endl;
            reverse(a.begin()+l, a.begin()+r+2);
        }
        return a;
    }
};