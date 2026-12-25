
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
using namespace std;

// 0: Chua tham
// 1: Dang tham
// 2: Da tham xong

bool dfs(int u, const vector<vector<int>>& adj,
         vector<int>& state, stack<int>& s) {
    state[u] = 1;

    for (int v : adj[u]) {
        // Phat hien chu trinh
        if (state[v] == 1)
            return false;

        if (state[v] == 0 && !dfs(v, adj, state, s))
            return false;
    }

    state[u] = 2;
    s.push(u);

    return true;
}

// Sap xep to-po bang DFS
bool topologicalSortDFS(const vector<vector<int>>& adj,
                        vector<int>& result) {
    int n = adj.size() - 1;
    vector<int> state(n + 1, 0);
    stack<int> s;
    result.clear();

    for (int u = 1; u <= n; u++) {
        if (state[u] == 0 && !dfs(u, adj, state, s))
            return false;
    }

    while (!s.empty()) {
        result.push_back(s.top());
        s.pop();
    }

    return true;
}

// Sap xep to-po bang Kahn
bool topologicalSortKahn(const vector<vector<int>>& adj,
                         vector<int>& result) {
    int n = adj.size() - 1;
    vector<int> indegree(n + 1, 0);
    queue<int> q;
    result.clear();

    // Tinh bac vao cua cac dinh
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u])
            indegree[v]++;
    }

    // Dua cac dinh co bac vao bang 0 vao hang doi
    for (int u = 1; u <= n; u++) {
        if (indegree[u] == 0)
            q.push(u);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.push_back(u);

        // Giam bac vao cua cac dinh ke
        for (int v : adj[u]) {
            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    // Kiem tra do thi co chu trinh hay khong
    return result.size() == n;
}

// Ham xuat ket qua
void printResult(const vector<int>& result) {
    for (int u : result)
        cout << u << " ";

    cout << endl;
}

int main() {
    int n, m;

    cout << "Nhap so dinh va so canh: ";
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);

    cout << "Nhap cac canh u v:" << endl;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    vector<int> result;

    // Chay thuat toan DFS
    cout << "Thu tu to-po DFS: ";

    if (topologicalSortDFS(adj, result))
        printResult(result);
    else
        cout << "Do thi co chu trinh." << endl;

    // Chay thuat toan Kahn
    cout << "Thu tu to-po Kahn: ";

    if (topologicalSortKahn(adj, result))
        printResult(result);
    else
        cout << "Do thi co chu trinh." << endl;

    return 0;
}
