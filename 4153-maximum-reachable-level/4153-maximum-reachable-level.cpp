class Solution {
public:
    int maxLevel(int x, int fr, int sr, int t) {
        int lim = 70;
        if (x < lim) {
            int d = min(lim-x,t/fr);
            x += d;
            t -= d * fr;
        }
        if (x >= lim && t > 0) {
            int d = t / sr; 
            x += d;
        }
        x = min(x, 100);
        return x;
    }
};