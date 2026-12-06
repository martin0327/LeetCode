using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int,int>;
vi dr = {-1,0,1,0};
vi dc = {0,1,0,-1};
const int inf = 2e9;

class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& a, vector<int>& tg) {
        int n = a.size(), m = a[0].size();
        int tr = tg[0], tc = tg[1];
        vvi dist(n, vi(m, inf));
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (i == 0) {
                    if (a[i][j]&1) {
                        dist[i][j] = 1;
                    }
                }
                if (j == m-1) {
                    if ((a[i][j]>>1)&1) {
                        dist[i][j] = 1;
                    }
                }
                if (i == n-1) {
                    if ((a[i][j]>>2)&1) {
                        dist[i][j] = 1;
                    }
                }
                if (j == 0) {
                    if ((a[i][j]>>3)&1) {
                        dist[i][j] = 1;
                    }
                }
            }
        }
        queue<pii> q;
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (dist[i][j] == 1) {
                    q.push({i,j});
                }
            }
        }
        while (q.size()) {
            auto [r,c] = q.front();
            q.pop();
            for (int i=0; i<4; i++) {
                if (a[r][c]>>i&1) {
                    int nr = r + dr[i];
                    int nc = c + dc[i];
                    if (nr < 0 || nr >= n) continue;
                    if (nc < 0 || nc >= m) continue;
                    if (dist[nr][nc] < inf) continue;
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr,nc});
                }
            }
        }
        int ans = dist[tr][tc];
        if (ans == inf) ans = -1;
        return ans;
    }
};