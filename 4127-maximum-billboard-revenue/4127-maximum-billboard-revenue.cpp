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
void reverse(vector<T> &a) {reverse(a.begin(), a.end());}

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
using vvp = vector<vp>;
using ti3 = tuple<ll,ll,ll>;
using vti3 = vector<ti3>;
using vs = vector<string>;

class Solution {
public:
    long long maxRevenue(vector<int>& a, vector<int>& rev, ll gap, ll boost) {
        int n = a.size();
        a.insert(a.begin(), 0);
        rev.insert(rev.begin(), 0);
        vi pre(n+1), suf(n+2);
        for (int i=1; i<=n; i++) {
            chmax(pre[i],pre[i-1]);
            // a[i]-gap >= a[j]
            auto it = upper_bound(a.begin(), a.end(), a[i]-gap);
            if (it == a.begin()) chmax(pre[i], rev[i]);
            else chmax(pre[i], rev[i] + pre[prev(it)-a.begin()]);
        }
        for (int i=n; i>=1; i--) {
            chmax(suf[i],suf[i+1]);
            // a[i]+gap <= a[j]
            auto it = lower_bound(a.begin(), a.end(), a[i]+gap);
            if (it == a.end()) chmax(suf[i], rev[i]);
            else chmax(suf[i], rev[i] + suf[it-a.begin()]);
        }
        ll ans = 0;
        for (int i=1; i<=n; i++) {
            chmax(ans, pre[i]);
            chmax(ans, suf[i]);
        }
        for (int i=1; i<=n; i++) {
            ll t = boost * rev[i];
            auto it1 = lower_bound(a.begin(), a.end(), a[i]+2*gap);
            if (it1 != a.end()) t += suf[it1-a.begin()];
            auto it2 = upper_bound(a.begin(), a.end(), a[i]-2*gap);
            if (it2 != a.begin()) t += pre[prev(it2)-a.begin()];
            chmax(ans, t);
        }
        return ans;
    }
};