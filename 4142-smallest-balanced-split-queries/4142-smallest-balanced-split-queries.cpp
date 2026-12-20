using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& qr) {
        int q = qr.size(), n = s.size(), sz = 26;
        vector<int> ans(q,-1);
        vvi pre(sz, vi(n));
        auto suf = pre;
        for (int i=0; i<n; i++) {
            int x = s[i] - 'a';
            for (int j=0; j<sz; j++) {
                if (i > 0) pre[j][i] = pre[j][i-1];
                if (j == x) pre[j][i] = 1;
            }
        }
        for (int i=n-1; i>=0; i--) {
            int x = s[i] - 'a';
            for (int j=0; j<sz; j++) {
                if (i < n-1) suf[j][i] = suf[j][i+1];
                if (j == x) suf[j][i] = 1;
            }
        }
        for (int i=0; i<q; i++) {
            auto l = qr[i][0]-'a';
            auto r = qr[i][1]-'a';
            ll lo = 0, hi = n-2, res = -1;
            while (lo <= hi) {
                ll mid = (lo+hi)/2;
                ll c1 = 0, c2 = 0;
                for (int x=l; x<=r; x++) {
                    if (pre[x][mid]) c1++;
                    if (suf[x][mid+1]) c2++;
                }
                if (c1 >= c2) {
                    if (c1 == c2) res = mid;
                    hi = mid - 1;
                }
                else lo = mid + 1;
            }
            ans[i] = res;
        }
        return ans;
    }
};