import java.util.*;


class Graph {

    // Adjacency List
    private Map<String, List<String>> adj;

    // Constructor
    Graph() {
        adj = new HashMap<>();
    }

    // Add edge (Undirected Graph)
    void addEdge(String u, String v) {

        adj.putIfAbsent(u, new ArrayList<>());
        adj.putIfAbsent(v, new ArrayList<>());

        adj.get(u).add(v);
        adj.get(v).add(u);
    }

    // Display adjacency list
    void display() {

        System.out.println("\nAdjacency List:");

        for (String vertex : adj.keySet()) {

            System.out.print(vertex + " -> ");

            for (String neighbor : adj.get(vertex)) {
                System.out.print(neighbor + " ");
            }

            System.out.println();
        }
    }

    // Breadth First Search (BFS)
    void BFS(String start) {

        Queue<String> q = new LinkedList<>();
        Map<String, Boolean> visited = new HashMap<>();

        q.add(start);
        visited.put(start, true);

        System.out.print("\nBFS Traversal: ");

        while (!q.isEmpty()) {

            String node = q.poll();

            System.out.print(node + " ");

            for (String neighbor : adj.get(node)) {

                if (!visited.containsKey(neighbor)) {

                    visited.put(neighbor, true);
                    q.add(neighbor);
                }
            }
        }

        System.out.println();
    }

    // Depth First Search (DFS)
    void DFS(String start) {

        Stack<String> st = new Stack<>();
        Map<String, Boolean> visited = new HashMap<>();

        st.push(start);

        System.out.print("\nDFS Traversal: ");

        while (!st.isEmpty()) {

            String node = st.pop();

            if (!visited.containsKey(node)) {

                System.out.print(node + " ");
                visited.put(node, true);
            }

            // Push neighbors into stack
            for (String neighbor : adj.get(node)) {

                if (!visited.containsKey(neighbor)) {

                    st.push(neighbor);
                }
            }
        }

        System.out.println();
    }

    // Degree of each vertex
    void degree() {

        System.out.println("\nDegree of Vertices:");

        for (String vertex : adj.keySet()) {

            System.out.println(vertex +
                    " -> Degree: " +
                    adj.get(vertex).size());
        }
    }
}

public class Main {

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        Graph g = new Graph();

        int edges;

        System.out.print("Enter number of edges: ");
        edges = sc.nextInt();

        System.out.println("Enter edges (vertex1 vertex2):");

        for (int i = 0; i < edges; i++) {

            String u = sc.next();
            String v = sc.next();

            g.addEdge(u, v);
        }

        // Display Graph
        g.display();

        // Starting vertex
        System.out.print(
            "\nEnter starting vertex for BFS and DFS: "
        );

        String start = sc.next();

        // BFS and DFS
        g.BFS(start);
        g.DFS(start);

        // Degree
        g.degree();

        sc.close();
    }
}