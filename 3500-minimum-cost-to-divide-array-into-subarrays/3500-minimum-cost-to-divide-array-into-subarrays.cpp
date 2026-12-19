template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }

using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
const ll inf = 2e18;

struct Line {
	mutable ll k, m, p;
	bool operator<(const Line& o) const { return k < o.k; }
	bool operator<(ll x) const { return p < x; }
};

struct LineContainer : deque<Line> {
    static const ll inf = LLONG_MAX;

    // Floored division
    ll div(ll a, ll b) { 
        return a / b - ((a ^ b) < 0 && a % b); 
    }

    // Intersection point: returns x such that for coord > x, line 'b' is better than 'a'
    // Assumes a.k < b.k (lines added in increasing slope order)
    ll isect(const Line& a, const Line& b) {
        if (a.k == b.k) return a.m > b.m ? inf : -inf;
        return div(b.m - a.m, a.k - b.k);
    }

    // Add a line: y = kx + m
    // MUST be added in non-decreasing order of k
    void add(ll k, ll m) {
        Line nw = {k, m, inf};
        
        // 1. Handle parallel lines (same slope)
        // Since k is increasing, if we see the same k, the new one is the latest.
        // If the new m is higher, it replaces the old one. If lower, ignore new one.
        if (!empty() && back().k == k) {
            if (back().m >= m) return;
            pop_back();
        }

        // 2. Maintain convex hull
        // We remove the last line if the new line 'nw' makes it redundant.
        // Redundant means: The intersection of (prev, curr) is >= intersection of (curr, nw).
        // Effectively, 'curr' is best only for a range that doesn't exist or is covered by 'prev'.
        while (size() >= 2) {
            // (*this)[size()-2] is the line before back()
            if ((*this)[size() - 2].p >= isect(back(), nw)) {
                pop_back();
            } else {
                break;
            }
        }

        // 3. Update the 'p' (right boundary) of the current back line
        if (!empty()) {
            back().p = isect(back(), nw);
        }
        
        push_back(nw);
    }

    // Query maximum value at x
    // MUST be queried with non-decreasing x
    ll query(ll x) {
        assert(!empty());
        
        // Remove lines from the front that are no longer optimal
        // If the first line's validity ends before x (l.p < x), it's useless.
        while (size() >= 2 && front().p < x) {
            pop_front();
        }
        
        return front().k * x + front().m;
    }

    // Optional: Use this if queries are NOT monotonic
    ll query_binary_search(ll x) {
        assert(!empty());
        // Find the first line where p >= x
        auto l = *lower_bound(begin(), end(), x, [](const Line& line, ll val) {
            return line.p < val;
        });
        return l.k * x + l.m;
    }
};

class Solution {
public:
    long long minimumCost(vector<int>& aa, vector<int>& cc, ll k) {
        vi a(aa.begin(), aa.end());
        vi c(cc.begin(), cc.end());
        ll n = a.size();
        a.insert(a.begin(), 0);
        c.insert(c.begin(), 0);
        vi A(n+1), C(n+1);
        for (int i=1; i<=n; i++) {
            A[i] = A[i-1] + a[i];
            C[i] = C[i-1] + c[i];
        }
        vvi dp(n+1, vi(n+1,inf));
        dp[0][0] = 0;
        for (int i=1; i<=n; i++) {
            auto lc = LineContainer();
            lc.add(0,0);
            for (int j=1; j<=n; j++) {
                chmin(dp[i][j], lc.query(A[j]) + C[j]*(A[j] + k*i));
                lc.add(-C[j], dp[i-1][j] - k*i*C[j]);
            }
        }
        auto ans = inf;
        for (int i=1; i<=n; i++) chmin(ans, dp[i][n]); 
        return ans;
    }
};