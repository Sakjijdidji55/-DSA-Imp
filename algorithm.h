//
// Created by HP on 2026/2/2.
//

class Algorithm {
public:
    Algorithm() = default;
    ~Algorithm() = default;
//    int maxSubArray(vector<int>& nums) {
//        int n = nums.size();
//        int dp[n];
//        dp[0] = nums[0];
//        int max = dp[0];
//        for (int i = 1; i < n; ++i) {
//            dp[i] = max(dp[i - 1] + nums[i], nums[i]);
//            max = max(max, dp[i]);
//        }
//        return max;
//    }

    static float quick_sqrt(float x) {
        long i;
        float x2, y;
        const float f = 1.5F;

        x2 = x * 0.5F;
        y = x;
        i = * (long *) (&y);
        i = 0x5f3759df - (i >> 1);
        y = * (float *) (&i);
        y = y * (f - (x2 * y * y));

        return 1.0F / y;
    }
};