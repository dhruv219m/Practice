//2076. Process Restricted Friend Requests
class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    vector<bool> friendRequests(int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests) {

        parent.resize(n);

        // Initially, everyone is in their own group
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto &req : requests) {

            int u = find(req[0]);
            int v = find(req[1]);

            // Already in the same group
            if (u == v) {
                result.push_back(true);
                continue;
            }

            bool valid = true;

            // Check all restrictions
            for (auto &r : restrictions) {

                int x = find(r[0]);
                int y = find(r[1]);

                // Would merging u and v violate a restriction?
                if ((x == u && y == v) ||
                    (x == v && y == u)) {

                    valid = false;
                    break;
                }
            }

            if (valid) {
                parent[u] = v;
                result.push_back(true);
            }
            else {
                result.push_back(false);
            }
        }

        return result;
    }
};
