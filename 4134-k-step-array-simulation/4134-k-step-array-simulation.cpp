class Solution {
public:
    vector<int> simulateArray(vector<int>& a, int k) {
        int n = a.size();
        auto b = a;
        while (k--) {
            b = a;
            for (int i=0; i<n; i++) {
                if (i > 0) {
                    if (a[i] > a[i-1]) b[i]++;
                }
                if (i < n-1) {
                    if (a[i] <= a[i+1]) b[i]--;
                }
            }
            swap(a,b);
        }
        return a;
    }
};