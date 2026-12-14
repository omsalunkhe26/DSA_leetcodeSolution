
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        auto count = [&](vector<vector<int>> g) {
            int ans = 0;

            for (int i = m - 2; i >= 0; i--) {
                for (int j = 1; j < n - 1; j++) {

                    if (g[i][j] == 1) {
                        g[i][j] = 1 + min({
                            g[i + 1][j - 1],
                            g[i + 1][j],
                            g[i + 1][j + 1]
                        });

                        ans += g[i][j] - 1;
                    }
                }
            }

            return ans;
        };

        // Count normal pyramids
        int ans = count(grid);

        // Reverse rows to count inverted pyramids
        reverse(grid.begin(), grid.end());

        ans += count(grid);

        return ans;
    }
};
