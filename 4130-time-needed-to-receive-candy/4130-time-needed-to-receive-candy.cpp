class Solution {
public:
    int candyDistribution(int x, int y) {
        y++;
        for (int i=0;;i++) {
            if (x >= 4 && y >= 8) {
                x -= 4;
                y -= 8;
            }
            else if (x >= 4) {
                x -= 4 + (8-y);
                y = 0;
            }
            else if (y >= 8) {
                y -= 8 + (4-x);
                x = 0;
            }
            else {
                x = 0, y = 0;
            }
            if (y <= 0) return 5*i;
        }
        return -1;
    }
};