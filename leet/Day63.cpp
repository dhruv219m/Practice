//3530. Maximum Profit from Valid Topological Order in DAG
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int N = 1 << n;

        vector<int> prereq(n, 0);

        // Store prerequisites of every node
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            prereq[v] |= (1 << u);
        }

        vector<long long> dp(N, LLONG_MIN);

        dp[0] = 0;

        for (int mask = 0; mask < N; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int pos = __builtin_popcount((unsigned)mask) + 1;

            for (int i = 0; i < n; i++) {

                // Skip already processed nodes
                if (mask & (1 << i))
                    continue;

                // Check whether all prerequisites are processed
                if ((prereq[i] & mask) != prereq[i])
                    continue;

                int newMask = mask | (1 << i);

                long long profit = dp[mask] + 1LL * score[i] * pos;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[N - 1];
    }
};
