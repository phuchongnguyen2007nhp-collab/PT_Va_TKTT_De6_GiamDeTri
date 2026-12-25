
class Solution {
public:
    vector<int> findOrder(int numCourses,
                          vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);
        vector<int> result;
        queue<int> q;

        // Xay dung do thi va tinh bac vao
        for (auto& p : prerequisites) {
            int a = p[0];
            int b = p[1];

            adj[b].push_back(a);
            indegree[a]++;
        }

        // Dua cac mon khong co mon tien quyet vao queue
        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        // Thuat toan Kahn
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

        // Kiem tra chu trinh
        if (result.size() != numCourses)
            return {};

        return result;
    }
};
