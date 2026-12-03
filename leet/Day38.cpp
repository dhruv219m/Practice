//1203. Sort Items by Groups Respecting Dependencies
class Solution {
public:

    // Topological Sort using Kahn's Algorithm
    vector<int> topoSort(
        int n,
        vector<vector<int>>& adj,
        vector<int>& indegree
    ) {
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Cycle detected
        if (ans.size() != n) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build both graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);

                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort of items
        vector<int> itemOrder =
            topoSort(n, itemGraph, itemIndegree);

        if (itemOrder.empty()) {
            return {};
        }

        // Step 5: Topological sort of groups
        vector<int> groupOrder =
            topoSort(m, groupGraph, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        // Step 6: Store items according to their groups
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Step 7: Construct final answer
        vector<int> ans;

        for (int g : groupOrder) {

            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
