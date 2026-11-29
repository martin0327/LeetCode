struct dsu {
  public:
    dsu() : _n(0) {}
    dsu(int n) : _n(n), parent_or_size(n, -1) {}

    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        return x;
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

  private:
    int _n;
    std::vector<int> parent_or_size;
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& b, vector<vector<int>>& rq) {
        vector<bool> ans;
        dsu uf(n);
        for (auto &xy : rq) {
            int x = xy[0], y = xy[1];
            if (uf.same(x,y)) ans.push_back(true);
            else {
                bool ok = true;
                for (auto &uv : b) {
                    if (!ok) break;
                    int u = uv[0], v = uv[1];
                    if (uf.same(x,u) && uf.same(y,v)) ok = false;
                    if (uf.same(x,v) && uf.same(y,u)) ok = false;
                }
                if (ok) {
                    ans.push_back(true);
                    uf.merge(x,y);
                }
                else ans.push_back(false);
            }
        }
        return ans;
    }
};