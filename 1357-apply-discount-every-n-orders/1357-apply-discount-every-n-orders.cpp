class Cashier {
public:
    int n,d,idx;
    map<int,int> mp;
    Cashier(int n, int d, vector<int>& prd, vector<int>& prc) {
        this->n = n;
        this->d = d;
        this->idx = 0;
        for (int j=0; j<prd.size(); j++) {
            mp[prd[j]] = prc[j];
        }
    }
    
    double getBill(vector<int> prd, vector<int> amt) {
        int m = prd.size();
        double ret = 0;
        for (int j=0; j<m; j++) {
            ret += mp[prd[j]] * amt[j];
        }
        idx++;
        if (idx % n == 0) {
            ret *= (100.0-d) / 100.0;
        }
        return ret;
    }
};