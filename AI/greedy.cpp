#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// ================= PRIMS ALGORITHM =================

void prims() {

    int n, e;

    cout << "\nEnter vertices and edges: ";
    cin >> n >> e;

    // Adjacency List
    vector<pair<int,int>> adj[n];

    cout << "Enter u v w:\n";

    for(int i=0; i<e; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    vector<bool> visited(n,false);

    // Min Heap -> {weight, vertex}
    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    pq.push({0,0});

    int cost = 0;

    while(!pq.empty()) {

        int weight = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if(visited[u])
            continue;

        visited[u] = true;

        cost += weight;

        for(auto x : adj[u]) {

            int v = x.first;
            int w = x.second;

            if(!visited[v]) {

                pq.push({w,v});
            }
        }
    }

    cout << "Minimum Cost = "
         << cost << endl;
}

// ================= KRUSKAL =================

struct Edge {

    int u,v,w;
};

bool cmp(Edge a, Edge b) {

    return a.w < b.w;
}

int parent[100];

// Find Parent
int findParent(int x) {

    if(parent[x] == x)
        return x;

    return parent[x] =
           findParent(parent[x]);
}

// Union
void unite(int a, int b) {

    parent[findParent(a)] =
    findParent(b);
}

void kruskal() {

    int n,e;

    cout << "\nEnter vertices and edges: ";
    cin >> n >> e;

    vector<Edge> edges(e);

    cout << "Enter u v w:\n";

    for(int i=0;i<e;i++) {

        cin >> edges[i].u
            >> edges[i].v
            >> edges[i].w;
    }

    // Initialize parent
    for(int i=0;i<n;i++)
        parent[i] = i;

    // Sort edges
    sort(edges.begin(),
         edges.end(),
         cmp);

    int cost = 0;

    cout << "\nMST Edges:\n";

    for(auto edge : edges) {

        int u = edge.u;
        int v = edge.v;
        int w = edge.w;

        if(findParent(u) !=
           findParent(v)) {

            cout << u
                 << " - "
                 << v
                 << " = "
                 << w << endl;

            cost += w;

            unite(u,v);
        }
    }

    cout << "Minimum Cost = "
         << cost << endl;
}

// ================= JOB SCHEDULING =================

struct Job {

    char id;
    int deadline;
    int profit;
};

bool compare(Job a, Job b) {

    return a.profit > b.profit;
}

void jobScheduling() {

    int n;

    cout << "\nEnter number of jobs: ";
    cin >> n;

    vector<Job> jobs(n);

    cout << "Enter id deadline profit:\n";

    for(int i=0;i<n;i++) {

        cin >> jobs[i].id
            >> jobs[i].deadline
            >> jobs[i].profit;
    }

    // Sort by profit
    sort(jobs.begin(),
         jobs.end(),
         compare);

    int maxDeadline = 0;

    for(auto job : jobs) {

        maxDeadline =
        max(maxDeadline,
            job.deadline);
    }

    vector<char> slot(maxDeadline,'-');

    int totalProfit = 0;

    for(auto job : jobs) {

        for(int j=job.deadline-1;
            j>=0;
            j--) {

            if(slot[j] == '-') {

                slot[j] = job.id;

                totalProfit +=
                job.profit;

                break;
            }
        }
    }

    cout << "\nScheduled Jobs:\n";

    for(char c : slot) {

        if(c != '-')
            cout << c << " ";
    }

    cout << "\nTotal Profit = "
         << totalProfit << endl;
}

// ================= DIJKSTRA =================

void dijkstra() {

    int n,e;

    cout << "\nEnter vertices and edges: ";
    cin >> n >> e;

    vector<pair<int,int>> adj[n];

    cout << "Enter u v w:\n";

    for(int i=0;i<e;i++) {

        int u,v,w;

        cin >> u >> v >> w;

        adj[u].push_back({v,w});
    }

    int source;

    cout << "Enter source: ";
    cin >> source;

    vector<int> dist(n,1e9);

    dist[source] = 0;

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    pq.push({0,source});

    while(!pq.empty()) {

        int d = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        for(auto x : adj[u]) {

            int v = x.first;
            int w = x.second;

            if(dist[v] > d + w) {

                dist[v] = d + w;

                pq.push({dist[v],v});
            }
        }
    }

    cout << "\nShortest Distances:\n";

    for(int i=0;i<n;i++) {

        cout << source
             << " -> "
             << i
             << " = "
             << dist[i]
             << endl;
    }
}

// ================= SELECTION SORT =================

void selectionSort() {

    int n;

    cout << "\nEnter size: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";

    for(int i=0;i<n;i++)
        cin >> arr[i];

    for(int i=0;i<n-1;i++) {

        int minIndex = i;

        for(int j=i+1;j<n;j++) {

            if(arr[j] <
               arr[minIndex]) {

                minIndex = j;
            }
        }

        swap(arr[i],
             arr[minIndex]);
    }

    cout << "\nSorted Array:\n";

    for(int x : arr)
        cout << x << " ";
}

// ================= MAIN =================

int main() {

    int choice;

    do {

        cout << "\n===== MENU =====\n";

        cout << "1. Prim's Algorithm\n";
        cout << "2. Kruskal Algorithm\n";
        cout << "3. Job Scheduling\n";
        cout << "4. Dijkstra Algorithm\n";
        cout << "5. Selection Sort\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                prims();
                break;

            case 2:
                kruskal();
                break;

            case 3:
                jobScheduling();
                break;

            case 4:
                dijkstra();
                break;

            case 5:
                selectionSort();
                break;

            case 6:
                cout << "Program Ended\n";
                break;

            default:
                cout << "Invalid Choice\n";
        }

    } while(choice != 6);

    return 0;
}