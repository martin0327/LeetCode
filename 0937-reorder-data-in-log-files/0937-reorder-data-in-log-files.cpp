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


vector<string> split_str(string s, const char delim = ' ') {
    vector<string> ret;
    stringstream ss(s);
    string t;
    while (getline(ss, t, delim)) {
        ret.push_back(t);
    }
    return ret;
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
    vector<string> reorderLogFiles(vector<string>& a) {
        vector<pair<string,string>> let;
        vector<string> dig;
        for (auto &s : a) {
            auto t = split_str(s);
            assert(t.size() > 1);
            auto ch = t[1][0];
            if ('a' <= ch && ch <= 'z') {
                string u;
                for (int i=1; i<t.size(); i++) {
                    u += t[i] + " ";
                }
                let.push_back({u,s});
            }
            else {
                dig.push_back(s);
            }
        }
        asort(let);
        for (auto [u,s] : let) cout << u << " " << s << endl;
        vector<string> ans;
        for (auto &[u,s] : let) ans.push_back(s);
        for (auto &s : dig) ans.push_back(s);
        return ans;
    }
};