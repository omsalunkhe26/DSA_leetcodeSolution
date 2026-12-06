
class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> degree;
    vector<vector<int>> ans;

    void dfs(int u) {
        while (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();

            dfs(v);

            ans.push_back({u, v});
        }
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // Step 1: Build graph and calculate degrees
        for (auto &p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            degree[u]++;
            degree[v]--;
        }

        // Step 2: Find starting node
        int start = pairs[0][0];

        for (auto &it : degree) {
            if (it.second == 1) {
                start = it.first;
                break;
            }
        }

        // Step 3: Perform Hierholzer's DFS
        dfs(start);

        // Step 4: Reverse the result
        reverse(ans.begin(), ans.end());

        return ans;
    }
};
