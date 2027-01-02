template<typename T1, typename T2>
void chmax(T1 &x, T2 y) { if (x < y) x = y; }
template<typename T1, typename T2>
void chmin(T1 &x, T2 y) { if (x > y) x = y; }
using pii = pair<int,int>;
const int inf = 2e9;
void debug(vector<int> a) {
    for (auto x : a ) cout << x << " ";
    cout << endl;
}
class ExamRoom {
public:
    int n;
    vector<int> a;
    ExamRoom(int n) {
        this->n = n;
    }
    
    int seat() {
        if (a.empty()) {
            a.push_back(0);
            return 0;
        }
        else {
            pii res = {inf,inf};
            if (a.front() != 0) {
                pii t = {-a.front(),0};
                chmin(res, t);
            }
            if (a.back() != n-1) {
                pii t = {-(n-1-a.back()),n-1};
                chmin(res, t);
            }
            int sz = a.size();
            for (int i=1; i<sz; i++) {
                int l = a[i-1], r = a[i];
                int d = (r-l)/2;
                pii t = {-d,l+d};
                chmin(res, t);
            }
            auto [_d, x] = res;
            // debug(a);
            // cout << _d << " " << x << endl;
            bool found = false;
            for (int i=0; i<sz; i++) {
                if (x < a[i]) {
                    found = true;
                    a.insert(a.begin()+i, x);
                    return x;
                }
            }
            if (!found) {
                a.push_back(x);
                return x;
            }
        }
        assert(false);
        return -1;
    }
    
    void leave(int x) {
        int sz = a.size();
        for (int i=0; i<sz; i++) {
            if (a[i] == x) {
                a.erase(a.begin()+i);
                return;
            }
        }
        assert(false);
    }
};