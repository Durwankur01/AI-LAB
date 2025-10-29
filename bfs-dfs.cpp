// #include <bits/stdc++.h>
// using namespace std;

// void BFS(int start, vector<vector<int>>& adj, int V) {
//     vector<bool> visited(V, false);
//     queue<int> q;

//     visited[start] = true;
//     q.push(start);

//     cout << "BFS starting from node " << start << ": ";

//     while (!q.empty()) {
//         int node = q.front();
//         q.pop();
//         cout << node << " ";

//         for (int neighbor : adj[node]) {
//             if (!visited[neighbor]) {
//                 visited[neighbor] = true;
//                 q.push(neighbor);
//             }
//         }
//     }
//     cout << endl;
// }

// void DFSUtil(int node, vector<vector<int>>& adj, vector<bool>& visited) {
//     visited[node] = true;
//     cout << node << " ";

//     for (int neighbor : adj[node]) {
//         if (!visited[neighbor]) {
//             DFSUtil(neighbor, adj, visited);
//         }
//     }
// }

// void DFS(int start, vector<vector<int>>& adj, int V) {
//     vector<bool> visited(V, false);
//     cout << "DFS starting from node " << start << ": ";
//     DFSUtil(start, adj, visited);
//     cout << endl;
// }

// int main() {
//     int V = 6; 
//     vector<vector<int>> adj(V);

//     adj[0] = {1, 2};
//     adj[1] = {0, 3, 4};
//     adj[2] = {0, 4};
//     adj[3] = {1, 5};
//     adj[4] = {1, 2, 5};
//     adj[5] = {3, 4};

//     BFS(0, adj, V);
//     DFS(0, adj, V);

//     return 0;
// }

#include <bits/stdc++.h>
using namespace std;

bool BFS(int start, int goal, vector<vector<int>>& adj, int V) {
    vector<bool> visited(V, false);
    vector<int> parent(V, -1); // to reconstruct path
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        if (node == goal) { // Goal found
            cout << "Goal found using BFS!\nPath: ";
            vector<int> path;
            for (int v = goal; v != -1; v = parent[v])
                path.push_back(v);
            reverse(path.begin(), path.end());
            for (int v : path) cout << v << " ";
            cout << endl;
            return true;
        }

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = node;
                q.push(neighbor);
            }
        }
    }
    return false; // Goal not found
}

bool DFSUtil(int node, int goal, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& path) {
    visited[node] = true;
    path.push_back(node);

    if (node == goal) {
        cout << "Goal found using DFS!\nPath: ";
        for (int v : path) cout << v << " ";
        cout << endl;
        return true;
    }

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            if (DFSUtil(neighbor, goal, adj, visited, path))
                return true; // stop if goal found
        }
    }

    path.pop_back(); // backtrack
    return false;
}

bool DFS(int start, int goal, vector<vector<int>>& adj, int V) {
    vector<bool> visited(V, false);
    vector<int> path;
    return DFSUtil(start, goal, adj, visited, path);
}

int main() {
    int V = 6; // Number of vertices
    vector<vector<int>> adj(V);

    // Example graph (undirected)
    adj[0] = {1, 2};
    adj[1] = {0, 3, 4};
    adj[2] = {0, 4};
    adj[3] = {1, 5};
    adj[4] = {1, 2, 5};
    adj[5] = {3, 4};

    int start = 0, goal = 5;

    BFS(start, goal, adj, V);
    DFS(start, goal, adj, V);

    return 0;
}

