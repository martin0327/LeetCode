class Solution {
public:
    vector<int> sortArrayByParityII(vector<int>& a) {
        int sz = 1001, n = a.size();
        vector<int> c(sz);
        for (auto &x : a) c[x]++;
        for (int i=0,j=0; i<n; i+=2) {
            while (!c[j]) j+=2;
            a[i] = j;
            c[j]--;
        }
        for (int i=1,j=1; i<n; i+=2) {
            while (!c[j]) j+=2;
            a[i] = j;
            c[j]--;
        }
        return a;
    }
};