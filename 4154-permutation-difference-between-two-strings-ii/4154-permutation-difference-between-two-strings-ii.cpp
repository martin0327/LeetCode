using ll = long long;
using vi = vector<ll>;
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        ll n = s.size(), ans = 0;
        map<char,vi> mp1,mp2;
        for (int i=0; i<n; i++) {
            mp1[s[i]].push_back(i);
            mp2[t[i]].push_back(i);
        }
        for (int i=0; i<26; i++) {
            char ch = 'a' + i;
            if (mp1.count(ch)) {
                auto &v1 = mp1[ch];
                auto &v2 = mp2[ch];
                int sz = v1.size();
                for (int j=0; j<sz; j++) {
                    auto x = v1[j];
                    auto y = v2[j];
                    ans += abs(x-y);
                }
            }
        }
        return ans;
    }
};