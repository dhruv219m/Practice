//2262. Total Appeal of A String
class Solution {
public:
    long long appealSum(string s) {

        int n = s.size();

        // Store previous occurrence of each character
        vector<int> last(26, -1);

        long long ans = 0;

        for (int i = 0; i < n; i++) {

            int c = s[i] - 'a';

            // Contribution of current character
            ans += 1LL * (i - last[c]) * (n - i);

            // Update last occurrence
            last[c] = i;
        }

        return ans;
    }
};
