
template<typename T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;
template<typename T>
using max_pq = priority_queue<T>;

template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
template<typename T>
void asort(vector<T> &a) {sort(a.begin(), a.end());}
template<typename T>
void dsort(vector<T> &a) {sort(a.rbegin(), a.rend());}

template<typename T>
vector<T> get_unique(vector<T> a) {
    asort(a);
    a.erase(unique(a.begin(), a.end()), a.end());
    return a;
}

using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using pii = pair<ll,ll>;
using vp = vector<pii>;
using ti3 = tuple<ll,ll,ll>;
using vti3 = vector<ti3>;
using vs = vector<string>;


template<typename T>
ll popcount(T x) {return __builtin_popcountll(x);}


class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& a) {
        vi dep(n);
        vi rdep(n);
        vvi adj(n);
        for (auto &uv : edges) {
            int u = uv[0], v = uv[1];
            adj[u].push_back(v);
            dep[v] |= (1<<u);
            rdep[u] |= (1<<v);
        }
        vi dp(1<<n);
        for (int mask=0; mask<(1<<n); mask++) {
            for (int i=0; i<n; i++) {
                if (mask>>i&1) continue;
                if ((rdep[i] & mask) > 0) continue;
                if ((dep[i] & mask) == dep[i]) {
                    ll nmask = mask + (1<<i);
                    ll cnt = popcount(nmask);
                    ll val = a[i] * cnt;
                    chmax(dp[nmask], dp[mask] + val);
                }
            }
        }
        return dp.back();
    }
};