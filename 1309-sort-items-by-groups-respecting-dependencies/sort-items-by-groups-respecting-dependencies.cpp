class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indeg) {
        int V = adj.size();
        queue<int> q;
        for (int i = 0; i < V; i++)
            if (indeg[i] == 0) q.push(i);
        vector<int> order;
        order.reserve(V);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == V ? order : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    groupAdj[group[b]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIndeg);
        vector<int> groupOrder = topoSort(groupAdj, groupIndeg);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> bucket(m);
        for (int it : itemOrder) bucket[group[it]].push_back(it);

        vector<int> res;
        res.reserve(n);
        for (int g : groupOrder)
            for (int it : bucket[g]) res.push_back(it);
        return res;
    }
};