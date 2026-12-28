//3964. Minimum Lights to Illuminate a Road
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Mark coverage from existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int coverage = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                // Place bulb at the rightmost possible position
                int pos = min(n - 1, i + 1);

                int l = max(0, pos - 1);
                int r = min(n - 1, pos + 1);

                ans++;

                // Update current coverage immediately
                diff[l]++;
                diff[r + 1]--;

                // Account for the bulb at current position
                coverage++;
            }
        }

        return ans;
    }
};
