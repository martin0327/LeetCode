using pii = pair<int,int>;
class RLEIterator {
public:
    vector<pii> a;
    RLEIterator(vector<int>& e) {
        int n = e.size();
        for (int i=0; i<n; i+=2) {
            a.push_back({e[i],e[i+1]});
        }
        reverse(a.begin(), a.end());
    }
    
    int next(int n) {
        while (a.size()) {
            auto [x,y] = a.back();
            if (n > x) {
                n -= x;
                a.pop_back();
            }
            else {
                x -= n;
                a.back().first = x;
                return y;
            }
        }
        return -1;
    }
};

/**
 * Your RLEIterator object will be instantiated and called as such:
 * RLEIterator* obj = new RLEIterator(encoding);
 * int param_1 = obj->next(n);
 */