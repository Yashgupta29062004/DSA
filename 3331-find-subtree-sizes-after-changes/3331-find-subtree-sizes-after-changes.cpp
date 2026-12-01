class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> adj(n);
        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        vector<int> new_parent = parent;
        vector<int> last_seen(26, -1);

        // First DFS: Determine the new parent for every node simultaneously
        auto dfs1 = [&](auto& self, int u) -> void {
            int char_idx = s[u] - 'a';
            int prev_ancestor = last_seen[char_idx];
            
            if (prev_ancestor != -1) {
                new_parent[u] = prev_ancestor;
            }
            
            last_seen[char_idx] = u;
            for (int v : adj[u]) {
                self(self, v);
            }
            last_seen[char_idx] = prev_ancestor; // Backtrack
        };

        dfs1(dfs1, 0);

        // Build the updated tree
        vector<vector<int>> new_adj(n);
        for (int i = 1; i < n; i++) {
            new_adj[new_parent[i]].push_back(i);
        }

        // Second DFS: Calculate subtree sizes in the final tree
        vector<int> ans(n, 1);
        auto dfs2 = [&](auto& self, int u) -> void {
            for (int v : new_adj[u]) {
                self(self, v);
                ans[u] += ans[v];
            }
        };

        dfs2(dfs2, 0);
        return ans;
    }
};