#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <stack>

using namespace std;

class Graph {
    map<string, vector<string>> adj;

public:
    // Add edge (undirected graph)
    void addEdge(string u, string v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display adjacency list
    void display() {
        cout << "\nAdjacency List:\n";
        for (auto i : adj) {
            cout << i.first << " -> ";
            for (auto j : i.second)
                cout << j << " ";
            cout << endl;
        }
    }

    // Breadth First Search (BFS)
    void BFS(string start) {
        queue<string> q;
        map<string, bool> visited;

        q.push(start);
        visited[start] = true;

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {
            string node = q.front();
            q.pop();

            cout << node << " ";

            for (auto neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
    }

    // Depth First Search (DFS)
    void DFS(string start) {
        stack<string> st;
        map<string, bool> visited;

        st.push(start);

        cout << "\nDFS Traversal: ";

        while (!st.empty()) {
            string node = st.top();
            st.pop();

            if (!visited[node]) {
                cout << node << " ";
                visited[node] = true;
            }

            // Push neighbors into stack
            for (auto neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    st.push(neighbor);
                }
            }
        }
        cout << endl;
    }

    // Degree of each vertex
    void degree() {
        cout << "\nDegree of Vertices:\n";

        for (auto i : adj) {
            cout << i.first << " -> Degree: "
                 << i.second.size() << endl;
        }
    }
};

int main() {
    Graph g;

    int edges;
    string u, v;

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (vertex1 vertex2):\n";

    for (int i = 0; i < edges; i++) {
        cin >> u >> v;
        g.addEdge(u, v);
    }

    // Display graph
    g.display();

    // Starting vertex for traversal
    string start;

    cout << "\nEnter starting vertex for BFS and DFS: ";
    cin >> start;

    // BFS and DFS
    g.BFS(start);
    g.DFS(start);

    // Degree
    g.degree();

    return 0;
}