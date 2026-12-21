//2060. Check if an Original String Exists Given Two Encoded Strings
class Solution {
public:
    unordered_set<string> visited;

    bool dfs(string &s1, string &s2,
             int i, int j, int diff) {

        // Both strings completely processed
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        // Memoization key
        string key = to_string(i) + "," +
                     to_string(j) + "," +
                     to_string(diff);

        if (visited.count(key)) {
            return false;
        }

        visited.insert(key);

        // Case 1: Process digits in s1
        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            for (int k = i;
                 k < s1.size() && isdigit(s1[k]);
                 k++) {

                num = num * 10 + (s1[k] - '0');

                if (dfs(s1, s2, k + 1, j,
                        diff + num)) {
                    return true;
                }
            }
        }

        // Case 2: Process digits in s2
        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            for (int k = j;
                 k < s2.size() && isdigit(s2[k]);
                 k++) {

                num = num * 10 + (s2[k] - '0');

                if (dfs(s1, s2, i, k + 1,
                        diff - num)) {
                    return true;
                }
            }
        }

        // Case 3: Extra characters in s1
        if (diff > 0 && j < s2.size() &&
            islower(s2[j])) {

            if (dfs(s1, s2, i, j + 1,
                    diff - 1)) {
                return true;
            }
        }

        // Case 4: Extra characters in s2
        if (diff < 0 && i < s1.size() &&
            islower(s1[i])) {

            if (dfs(s1, s2, i + 1, j,
                    diff + 1)) {
                return true;
            }
        }

        // Case 5: Both characters match
        if (diff == 0 &&
            i < s1.size() && j < s2.size() &&
            islower(s1[i]) && islower(s2[j]) &&
            s1[i] == s2[j]) {

            if (dfs(s1, s2, i + 1, j + 1,
                    0)) {
                return true;
            }
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        visited.clear();
        return dfs(s1, s2, 0, 0, 0);
    }
};
