using ll = long long;
using vi = vector<ll>;
class Solution {
public:
    long long countPairs(vector<int>& aa, ll d) {
        vi a(aa.begin(), aa.end());
        ll n = a.size(), ans = 0;
        auto f = [&] (ll x) {
            ll ret = 0;
            while (x) {
                ret += x % 10;
                x /= 10;
            }
            return ret;
        };

        map<ll,ll> mp;
        for (int i=0; i<n; i++) {
            if (i >= d) mp[f(a[i-d])]++;
            auto x = f(a[i]);
            ans += mp[x];
        }
        return ans;
    }
};