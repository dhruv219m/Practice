//3545. Minimum Deletions for At Most K Distinct Characters
class Solution {
public:
    int minDeletion(string s, int k) {

        // Step 1: Count frequencies
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        // Step 2: Store non-zero frequencies
        vector<int> v;

        for (int f : freq) {
            if (f > 0) {
                v.push_back(f);
            }
        }

        // Step 3: Sort frequencies
        sort(v.begin(), v.end());

        // Step 4: Calculate deletions
        int deletions = 0;
        int extra = v.size() - k;

        // Remove least frequent characters
        for (int i = 0; i < extra; i++) {
            deletions += v[i];
        }

        return deletions;
    }
};
