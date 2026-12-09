//2301. Match Substring After Replacement
class Solution {
public:
    int getId(char c) {
        if (c >= 'a' && c <= 'z')
            return c - 'a';

        if (c >= 'A' && c <= 'Z')
            return c - 'A' + 26;

        return c - '0' + 52;
    }

    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool mp[62][62] = {};

        // Store allowed replacements
        for (auto &v : mappings) {
            int a = getId(v[0]);
            int b = getId(v[1]);

            mp[a][b] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible window
        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            for (int j = 0; j < m; j++) {

                if (s[i + j] == sub[j])
                    continue;

                int a = getId(sub[j]);
                int b = getId(s[i + j]);

                if (!mp[a][b]) {
                    valid = false;
                    break;
                }
            }

            if (valid)
                return true;
        }

        return false;
    }
};
