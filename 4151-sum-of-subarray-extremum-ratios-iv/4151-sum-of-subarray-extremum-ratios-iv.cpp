template<typename T> T op_max(T x, T y) {return max(x,y);}
template<typename T> T op_min(T x, T y) {return min(x,y);}

template<typename T,  T (*op)(T, T)>
struct sparse_table {
    int n,m;
    vector<vector<T>> table;

    inline T merge(T x, T y) {
        return op(x, y);
    }

    sparse_table(vector<T> &a) {
        n = a.size();
        m = __lg(n) + 1;
        table.assign(m, vector<T>(n));
        for (int i = 0; i < n; i++) table[0][i] = a[i];
        for (int i = 1; i < m; i++) {
            for (int j = 0; j + (1<<i) <= n; j++) {
                table[i][j] = merge(table[i-1][j], table[i-1][j + (1<<(i-1))]);
            }
        }
    }

    T query(int l, int r) {
        // l, r : inclusive
        assert(l<=r && 0<=l && r< n);
        int u = __lg(r-l+1);
        return merge(table[u][l], table[u][r-(1<<u)+1]);
    }

    T query(int l, int r, T e) {
        // e for identity
        l = max(l,0);
        r = min(r,n-1);
        int u = __lg(r-l+1);
        if (l<=r) return merge(table[u][l], table[u][r-(1<<u)+1]);
        else return e;
    }
};

template<typename T> using max_spt = sparse_table<T,op_max>;
template<typename T> using min_spt = sparse_table<T,op_min>;

template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
template<typename T>
void asort(vector<T> &a) {sort(a.begin(), a.end());}
template<typename T>
void dsort(vector<T> &a) {sort(a.rbegin(), a.rend());}

using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using pii = pair<ll,ll>;
using vp = vector<pii>;

class Solution {
public:
    long long extremumRatioSum(vector<int>& aa) {
        vi a(aa.begin(), aa.end());
        auto mx = *max_element(a.begin(), a.end());
        ll n = a.size(), ans = 0;
        max_spt<ll> spt(a);
        vp b(n);
        for (int i=0; i<n; i++) {
            b[i] = {a[i],i};
        }
        asort(b);

        set<ll> s;
        for (auto [x,i] : b) {
            ll lim = mx / x;
            auto it = s.lower_bound(i);
            int l = (it == s.begin()) ? 0 : (*prev(it)+1);
            int r = (it == s.end()) ? (n-1) : (*it-1);
            for (ll y=lim; y>=1; y--) {
                if (l > r) break;
                int nl=l-1, nr = r+1;
                // debug(x,y,l,r,nl,nr);
                {
                    ll lo = i, hi = r;
                    while (lo <= hi) {
                        ll mid = (lo+hi)/2;
                        if (spt.query(i,mid) >= y*x) {
                            nr = mid;
                            hi = mid - 1;
                        }
                        else lo = mid + 1;
                    }
                }
                {
                    ll lo = l, hi = i;
                    while (lo <= hi) {
                        ll mid = (lo+hi)/2;
                        if (spt.query(mid,i) >= y*x) {
                            nl = mid;
                            lo = mid + 1;
                        }
                        else hi = mid - 1;
                    }
                }

                ll dr = r - nr + 1;
                ll dl = nl - l + 1;
                // if (dl == 0) {
                //     ll cnt = dr * (i-nl);
                //     ans += cnt * y;
                //     // debug(x,y,l,r,dr);
                // }
                // else if (dr == 0) {
                //     ll cnt = dl * (nr-i);
                //     ans += cnt * y;
                //     // debug(x,y,l,r,dl);
                // }
                // else {
                ll cnt = dr * (i-nl);
                cnt += dl * (nr-i);
                cnt += dr * dl;

                // debug(x,y,l,r,nl,nr,dl,dr,cnt);
                ans += cnt * y;
                // }
                // debug(ans);

                l = nl + 1;
                r = nr - 1;
            }
            // {
            //     auto it = s.lower_bound(i);
            //     ll l = i+1;
            //     ll r = (it==s.end()) ? (n-1) : (*it-1);
            //     if (l <= r) {
            //         ll lim = mx / x;
            //         for (ll y=lim; y>=1; y--) {
            //             ll lo = l, hi = r, idx = -1;
            //             while (lo <= hi) {
            //                 ll mid = (lo+hi)/2;
            //                 if (spt.query(l,mid) >= y*x) {
            //                     idx = mid;
            //                     hi = mid - 1;
            //                 }
            //                 else lo = mid + 1;
            //             }
            //             if (idx != -1) {
            //                 auto delta = y*(r-idx+1);
            //                 debug(x,y,l,r,idx,delta);
            //                 ans += y * (r-idx+1);
            //                 r = idx - 1;
            //             }
            //         }
            //     }
            // }
            // {
            //     auto it = s.lower_bound(i);
            //     ll l = (it==s.begin()) ? 0 : (*prev(it)+1); 
            //     ll r = i-1;
            //     if (l <= r) {
            //         ll lim = mx / x;
            //         for (ll y=lim; y>=1; y--) {
            //             ll lo = l, hi = r, idx = -1;
            //             while (lo <= hi) {
            //                 ll mid = (lo+hi)/2;
            //                 if (spt.query(mid,r) >= y * x) {
            //                     idx = mid;
            //                     lo = mid + 1;
            //                 }
            //                 else hi = mid - 1;
            //             }
            //             if (idx != -1) {
            //                 auto delta = y*(idx-l+1);
            //                 debug(x,y,l,r,idx,delta);
            //                 ans += y * (idx-l+1);
            //                 l = idx + 1;
            //             }
            //         }
            //     }
            // }

            s.insert(i);
        }

        return ans;
    }
};