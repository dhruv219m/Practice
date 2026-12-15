//3983. Subsequence After One Replacement
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> left(n + 1, 0);
        vector<int> right(n + 1, 0);

        // Prefix matching
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) {
                left[i + 1] = m + 1;
            } else {
                j++;
                left[i + 1] = j;
            }
        }

        // Suffix matching
        j = m - 1;
        right[n] = m;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) {
                right[i] = -1;
            } else {
                right[i] = j;
                j--;
            }
        }

        // Try replacing each character
        for (int i = 0; i < n; i++) {
            if (left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
