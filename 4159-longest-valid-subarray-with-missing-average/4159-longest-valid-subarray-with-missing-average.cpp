template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
using ll = long long;
using vi = vector<ll>;
class Solution {
public:
    int longestValidSubarray(vector<int>& aa) {
        vi a(aa.begin(), aa.end());
        int n = a.size(), ans = 0;
        for (int i=0; i<n; i++) {
            set<int> s;
            ll cum = 0;
            for (int j=i; j<n; j++) {
                s.insert(a[j]);
                cum += a[j];
                ll len = j - i + 1;
                if (cum % len == 0) {
                    auto avg = cum / len;
                    if (!s.count(avg)) {
                        chmax(ans, len);
                    }
                }
            }
        }
        return ans;
    }
};