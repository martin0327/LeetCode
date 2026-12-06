template<typename T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;
template<typename T>
using max_pq = priority_queue<T>;
template<typename T>
void asort(vector<T> &a) {sort(a.begin(), a.end());}
template<typename T>
void dsort(vector<T> &a) {sort(a.rbegin(), a.rend());}
using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using pii = pair<ll,ll>;
ll sz[9];
map<vi,ll> inv[9];
vvi adj[9];
const ll inf = 2e18;

class Solution {
public:
    int sortArray(vector<int>& a, vector<int>& pre, vector<int>& cost) {
        if (inv[1].empty()) {
            for (int n=1; n<=8; n++) {
                vi a;
                for (int i=0; i<n; i++) a.push_back(i);
                do {
                    inv[n][a] = sz[n]++;
                } while (next_permutation(a.begin(), a.end()));
                asort(a);
                adj[n] = vvi(sz[n]);
                do {
                    for (int d=1; d<=n; d++) {
                        auto b = a;
                        reverse(b.begin(), b.begin()+d);
                        adj[n][inv[n][a]].push_back(inv[n][b]);
                    }
                } while (next_permutation(a.begin(), a.end()));
            }
        }
        int n = a.size(), m = pre.size();
        vi dist(sz[n], inf);
        min_pq<pii> pq;
        int src, tg;
        {
            vi t(a.begin(), a.end());
            src = inv[n][t];
            asort(t);
            tg = inv[n][t];
        }
        pq.push({0,src});
        dist[src] = 0;
        while (pq.size()) {
            auto [d,u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (int i=0; i<m; i++) {
                auto p = pre[i];
                auto c = cost[i];
                auto v = adj[n][u][p-1];
                int nd = dist[u] + c;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push({nd,v});
                }
            }
        }
        auto ans = dist[tg];
        if (ans == inf) ans = -1;
        return ans;
    }
};