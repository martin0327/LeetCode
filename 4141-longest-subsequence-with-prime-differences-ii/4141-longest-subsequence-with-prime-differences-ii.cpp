template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
using ll = long long;
using vi = vector<ll>;
vi primes, spf; 
void init_spf(ll n) {
    spf.resize(n+1);
    for (int i=2; i <= n; i++) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (int j = 0; i * primes[j] <= n; j++) {
            spf[i * primes[j]] = primes[j];
            if (primes[j] == spf[i]) {
                break;
            }
        }
    }
}

vi get_pfactors(ll x) {
    vi ret;
    while (x != 1) {
        ret.push_back(spf[x]);
        x = x / spf[x];
    }
    return ret;
}

class Solution {
public:
    int longestGoodSubsequence(vector<int>& a) {
        if (primes.empty()) {
            int sz = 1e7;
            init_spf(sz);
        }
        int n = a.size();
        vi dp(n,1);
        for (int i=1; i<n; i++) {
            for (int j=0; j<i; j++) {
                auto x = abs(a[i]-a[j]);
                if (x > 0 && spf[x] == x) chmax(dp[i], dp[j]+1);
            }
        }
        auto ans = *max_element(dp.begin(), dp.end());
        return ans;
    }
};