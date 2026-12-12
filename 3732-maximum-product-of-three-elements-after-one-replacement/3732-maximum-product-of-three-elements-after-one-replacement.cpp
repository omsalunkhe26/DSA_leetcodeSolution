
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0, max2 = 0;

        for (int num : nums) {
            long long x = abs((long long)num);

            if (x > max1) {
                max2 = max1;
                max1 = x;
            }
            else if (x > max2) {
                max2 = x;
            }
        }

        return max1 * max2 * 100000;
    }
};
