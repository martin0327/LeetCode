template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
using ll = long long;
using vi = vector<ll>;
class Solution {
public:
    long long maxRevenue(vector<int>& a, vector<int>& rev, ll gap, ll boost) {
        int n = a.size();
        a.insert(a.begin(), 0);
        rev.insert(rev.begin(), 0);
        vi pre(n+1), suf(n+2);
        for (int i=1; i<=n; i++) {
            chmax(pre[i],pre[i-1]);
            // a[i]-gap >= a[j]
            auto it = upper_bound(a.begin(), a.end(), a[i]-gap);
            if (it == a.begin()) chmax(pre[i], rev[i]);
            else chmax(pre[i], rev[i] + pre[prev(it)-a.begin()]);
        }
        for (int i=n; i>=1; i--) {
            chmax(suf[i],suf[i+1]);
            // a[i]+gap <= a[j]
            auto it = lower_bound(a.begin(), a.end(), a[i]+gap);
            if (it == a.end()) chmax(suf[i], rev[i]);
            else chmax(suf[i], rev[i] + suf[it-a.begin()]);
        }
        ll ans = 0;
        for (int i=1; i<=n; i++) {
            chmax(ans, pre[i]);
            chmax(ans, suf[i]);
        }
        for (int i=1; i<=n; i++) {
            ll t = boost * rev[i];
            auto it1 = lower_bound(a.begin(), a.end(), a[i]+2*gap);
            if (it1 != a.end()) t += suf[it1-a.begin()];
            auto it2 = upper_bound(a.begin(), a.end(), a[i]-2*gap);
            if (it2 != a.begin()) t += pre[prev(it2)-a.begin()];
            chmax(ans, t);
        }
        return ans;
    }
};