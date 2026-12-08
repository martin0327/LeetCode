using vi = vector<int>;
using pii = pair<int,int>;
using vp = vector<pii>;
class Solution {
public:
    vector<int> advantageCount(vector<int>& a, vector<int>& b) {
        int n = a.size();
        vp c(n);
        for (int i=0; i<n; i++) c[i] = {b[i],i};
        sort(c.rbegin(), c.rend());
        vi ans(n,-1);
        priority_queue<int> pq;
        for (auto x : a) pq.push(x);
        for (auto [x,i] : c) {
            if (pq.size() && pq.top() > x) {
                ans[i] = pq.top();;
                pq.pop();
            }
        }
        for (int i=0; i<n; i++) {
            if (ans[i] == -1) {
                assert(pq.size());
                ans[i] = pq.top();
                pq.pop();
            }
        }
        return ans;
    }
};