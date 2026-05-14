#include <iostream>      // For input and output
#include <vector>        // For using vector
#include <queue>         // For priority queue
#include <set>           // For visited states
#include <cmath>         // For abs()
#include <algorithm>     // For swap()

using namespace std;     // Avoid writing std:: again and again

// Node class stores each puzzle state
class Node {
public:

    // 2D vector to store puzzle state
    vector<vector<int>> state;

    // g = cost from start
    // h = heuristic value
    int g, h;

    // Position of blank tile (0)
    int x, y;

    // Pointer to parent node
    Node* parent;

    // Constructor
    Node(vector<vector<int>> s, int g, int x, int y,
         Node* parent, vector<vector<int>> goal) {

        // Store current puzzle state
        this->state = s;

        // Store path cost
        this->g = g;

        // Store blank tile position
        this->x = x;
        this->y = y;

        // Store parent node
        this->parent = parent;

        // Calculate heuristic value
        this->h = manhattan(s, goal);
    }

    // f(n) = g(n) + h(n)
    int f() const {
        return g + h;
    }

    // Manhattan Distance Heuristic Function
    static int manhattan(vector<vector<int>> curr,
                         vector<vector<int>> goal) {

        int dist = 0;

        // Traverse current state
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                // Current value
                int val = curr[i][j];

                // Ignore blank tile
                if (val != 0) {

                    // Find value in goal state
                    for (int r = 0; r < 3; r++) {
                        for (int c = 0; c < 3; c++) {

                            // If same value found
                            if (goal[r][c] == val) {

                                // Add Manhattan distance
                                dist += abs(i - r) + abs(j - c);
                            }
                        }
                    }
                }
            }
        }

        // Return total distance
        return dist;
    }

    // Convert puzzle state into string
    // Used for checking visited states
    string key() {

        string s = "";

        // Convert all values into single string
        for (auto row : state) {
            for (int v : row) {

                // Convert int to character
                s += char(v + '0');
            }
        }

        return s;
    }
};

// Comparator for priority queue
// Smaller f(n) gets higher priority
struct Compare {

    bool operator()(Node* a, Node* b) {

        return a->f() > b->f();
    }
};

// Main A* Puzzle Solver Class
class AStar8Puzzle {

public:

    // Goal state
    vector<vector<int>> goal;

    // Direction arrays
    // Up, Down, Left, Right
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    // Check if move is valid
    bool valid(int x, int y) {

        return (x >= 0 && y >= 0 && x < 3 && y < 3);
    }

    // Print one puzzle state
    void printNode(Node* n) {

        cout << "Current State:\n";

        // Print matrix
        for (auto row : n->state) {

            for (int v : row) {

                cout << v << " ";
            }

            cout << endl;
        }

        // Print costs
        cout << "g = " << n->g
             << ", h = " << n->h
             << ", f = " << n->f() << endl;

        cout << endl;
    }

    // Print complete path recursively
    void printPath(Node* node) {

        // Base condition
        if (node == NULL)
            return;

        // Print parent first
        printPath(node->parent);

        // Print current node
        printNode(node);
    }

    // Solve puzzle using A* Algorithm
    void solve(vector<vector<int>> initial,
               int sx, int sy) {

        // Priority Queue (Min Heap)
        priority_queue<Node*,
                       vector<Node*>,
                       Compare> open;

        // Closed set stores visited states
        set<string> closed;

        // Count iterations
        int iteration = 0;

        // Create start node
        Node* start =
            new Node(initial,
                     0,
                     sx,
                     sy,
                     NULL,
                     goal);

        // Push start node into queue
        open.push(start);

        // Continue until queue becomes empty
        while (!open.empty()) {

            // Get node with smallest f(n)
            Node* curr = open.top();

            // Remove from queue
            open.pop();

            iteration++;

            // Goal reached
            if (curr->h == 0) {

                cout << "\nGOAL STATE REACHED\n";

                cout << "Total Iterations: "
                     << iteration << endl << endl;

                // Print solution path
                printPath(curr);

                return;
            }

            // Mark state as visited
            closed.insert(curr->key());

            // Explore all 4 directions
            for (int i = 0; i < 4; i++) {

                // New coordinates
                int nx = curr->x + dx[i];
                int ny = curr->y + dy[i];

                // Check valid move
                if (valid(nx, ny)) {

                    // Copy current state
                    vector<vector<int>> newState =
                        curr->state;

                    // Swap blank tile
                    swap(newState[curr->x][curr->y],
                         newState[nx][ny]);

                    // Create child node
                    Node* child =
                        new Node(newState,
                                 curr->g + 1,
                                 nx,
                                 ny,
                                 curr,
                                 goal);

                    // If not visited
                    if (closed.find(child->key())
                        == closed.end()) {

                        // Push into queue
                        open.push(child);
                    }
                }
            }
        }

        // No solution found
        cout << "Solution not found.\n";
    }
};

// Main Function
int main() {

    // Create puzzle object
    AStar8Puzzle puzzle;

    // Initial state matrix
    vector<vector<int>> start(3,
                              vector<int>(3));

    // Goal state matrix
    puzzle.goal.resize(3,
                       vector<int>(3));

    // Blank tile position
    int zx = 0, zy = 0;

    // Input initial state
    cout << "Enter Initial State "
         << "(use 0 for blank):\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            cin >> start[i][j];

            // Store blank tile position
            if (start[i][j] == 0) {

                zx = i;
                zy = j;
            }
        }
    }

    // Input goal state
    cout << "Enter Goal State:\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            cin >> puzzle.goal[i][j];
        }
    }

    // Solve puzzle
    puzzle.solve(start, zx, zy);

    return 0;
}