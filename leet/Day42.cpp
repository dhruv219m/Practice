//2086. Minimum Number of Food Buckets to Feed the Hamsters
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int ans = 0;

        vector<bool> bucket(n, false);

        for (int i = 0; i < n; i++) {

            if (hamsters[i] == '.') {
                continue;
            }

            // Already fed by left bucket
            if (i > 0 && bucket[i - 1]) {
                continue;
            }

            // Prefer placing bucket on right
            if (i + 1 < n && hamsters[i + 1] == '.') {
                bucket[i + 1] = true;
                ans++;
            }

            // Otherwise place bucket on left
            else if (i > 0 && hamsters[i - 1] == '.') {
                bucket[i - 1] = true;
                ans++;
            }

            // Impossible to feed this hamster
            else {
                return -1;
            }
        }

        return ans;
    }
};
