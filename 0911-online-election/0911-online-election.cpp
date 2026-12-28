class TopVotedCandidate {
public:
    int n,mx;
    vector<int> cnt, b, c;
    TopVotedCandidate(vector<int>& a, vector<int>& b) {
        n = a.size();
        cnt.assign(n,0);
        c.assign(n,-1);
        this->b = b;
        mx = 0;
        for (int i=0; i<n; i++) {
            auto &x = cnt[a[i]];
            if (++x >= mx) {
                mx = x;
                c[i] = a[i];
            }
            else c[i] = c[i-1];
        }
    }
    
    int q(int t) {
        auto it = upper_bound(b.begin(), b.end(), t);
        assert(it != b.begin());
        auto i = it - b.begin() - 1;
        return c[i];
    }
};