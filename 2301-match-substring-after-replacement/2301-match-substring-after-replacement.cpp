
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        // Step 1: Store allowed replacements
        bool mp[128][128] = {};

        for (auto &p : mappings) {
            mp[p[0]][p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Step 2: Check every possible window
        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            // Step 3: Compare characters
            for (int j = 0; j < m; j++) {

                char a = sub[j];
                char b = s[i + j];

                if (a != b && !mp[a][b]) {
                    valid = false;
                    break;
                }
            }

            // Step 4: Found a valid window
            if (valid) {
                return true;
            }
        }

        return false;
    }
};
