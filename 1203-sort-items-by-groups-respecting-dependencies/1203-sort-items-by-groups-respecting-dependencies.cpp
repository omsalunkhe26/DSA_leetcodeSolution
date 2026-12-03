
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> result;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            result.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (result.size() != indegree.size())
            return {};

        return result;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // Step 2: Create two graphs
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build dependency graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item dependency
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency (only between different groups)
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort groups
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree);

        if (groupOrder.empty() && m > 0)
            return {};

        // Step 5: Topological sort items
        vector<int> itemOrder = topoSort(itemAdj, itemIndegree);

        if (itemOrder.empty() && n > 0)
            return {};

        // Step 6: Store sorted items by group
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Step 7: Build final answer following group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
