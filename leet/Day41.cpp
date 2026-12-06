//2097. Valid Arrangement of Pairs
#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> balance; // outDegree - inDegree
        adj.reserve(pairs.size() * 2);
        balance.reserve(pairs.size() * 2);

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            balance[u] += 1;
            balance[v] -= 1;
        }

        int start = pairs[0][0];
        for (const auto& [node, diff] : balance) {
            if (diff == 1) {
                start = node;
                break;
            }
        }

        vector<int> order;
        order.reserve(pairs.size() + 1);
        vector<int> stk;
        stk.reserve(pairs.size() + 1);
        stk.push_back(start);

        while (!stk.empty()) {
            int u = stk.back();
            auto it = adj.find(u);
            if (it != adj.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                stk.push_back(v);
            } else {
                order.push_back(u);
                stk.pop_back();
            }
        }

        reverse(order.begin(), order.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < order.size(); ++i) {
            ans.push_back({order[i], order[i + 1]});
        }
        return ans;
    }
};
