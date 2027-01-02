//3872. Longest Arithmetic Sequence After Changing At Most One Element
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int x : L)
            ans = max(ans, x);

        for (int x : R)
            ans = max(ans, x);

        // Replace first or last element
        for (int i = 0; i < n; i++) {
            if (i == 0) {
                ans = max(ans, R[1] + 1);
            }
            else if (i == n - 1) {
                ans = max(ans, L[n - 2] + 1);
            }
            else {
                int d = nums[i + 1] - nums[i - 1];

                if (d % 2 == 0) {
                    int diff = d / 2;
                    int left = 0, right = 0;

                    if (i >= 2 &&
                        nums[i - 1] - nums[i - 2] == diff)
                        left = L[i - 1] - 1;

                    if (i + 2 < n &&
                        nums[i + 2] - nums[i + 1] == diff)
                        right = R[i + 1] - 1;

                    ans = max(ans, left + right + 3);
                }

                ans = max(ans, L[i - 1] + 1);
                ans = max(ans, R[i + 1] + 1);
            }
        }

        return min(ans, n);
    }
};
