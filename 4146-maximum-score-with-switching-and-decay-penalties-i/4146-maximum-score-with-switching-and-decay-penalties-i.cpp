template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
using ll = long long;
const int mxsz = 1005;
const ll inf = 2e18;
ll dp[mxsz][mxsz][3];
class Solution {
public:
    long long maxScore(vector<vector<int>>& ev, vector<vector<int>>& cost, vector<int>& decay) {
        ll n = ev.size();
        for (int i=0; i<n; i++) {
            for (int j=0; j<=n; j++) {
                for (int l=0; l<3; l++) {
                    dp[i][j][l] = -inf;
                }
            }
        }
        for (int i=0; i<3; i++) {
            dp[0][1][i] = ev[0][i];
        }
        for (int i=0; i+1<n; i++) {
            for (ll j=0; j<n; j++) {
                for (int l=0; l<3; l++) {
                    if (dp[i][j][l] == -inf) continue;
                    int ni = i + 1;
                    for (int nl=0; nl<3; nl++) {
                        if (l == nl) {
                            int nj = j+1;
                            chmax(dp[ni][nj][nl], dp[i][j][l] + ev[i+1][nl] - (decay[nl] * j));
                        }
                        else {
                            int nj = 1;
                            chmax(dp[ni][nj][nl], dp[i][j][l] + ev[i+1][nl] - cost[l][nl]);
                        }
                    }
                }
            }
        }
        ll ans = -inf;
        for (int j=0; j<=n; j++) {
            for (int l=0; l<3; l++) {
                chmax(ans, dp[n-1][j][l]);
            }
        }
        return ans;
    }
};