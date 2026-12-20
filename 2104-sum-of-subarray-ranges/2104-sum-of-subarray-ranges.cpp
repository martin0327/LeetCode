using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using pii = pair<ll,ll>;
class Solution {
public:
    long long subArrayRanges(vector<int>& a) {
        ll n = a.size(), neg = 0, cum = 0;
        stack<pii> st;
        for (int i=0; i<n; i++) {
            if (st.empty()) {
                st.push({a[i],1});
                cum += a[i];
            }
            else {
                ll cnt = 1;
                while (st.size() && st.top().first  >= a[i]) {
                    auto [x,y] = st.top();
                    cnt += y;
                    st.pop();
                    cum -= x*y;
                }cum += a[i] * cnt;
                st.push({a[i],cnt});
            }
            neg += cum; 
        }
        ll pos = 0;
        cum = 0;
        while (st.size()) st.pop();

        for (int i=0; i<n; i++) {
            if (st.empty()) {
                st.push({a[i],1});
                cum += a[i];
            }
            else {
                ll cnt = 1;
                while (st.size() && st.top().first  <= a[i]) {
                    auto [x,y] = st.top();
                    cnt += y;
                    st.pop();
                    cum -= x*y;
                }
                cum += a[i] * cnt;
                st.push({a[i],cnt});
            }
            pos += cum; 
        }
        ll ans = pos - neg;
        return ans;
    }
};